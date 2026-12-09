import numpy as np
from opendbc.can import CANPacker
from opendbc.car import Bus, DT_CTRL, structs
from opendbc.car.carlog import carlog
from opendbc.car.lateral import apply_driver_steer_torque_limits
from opendbc.car.common.conversions import Conversions as CV
from opendbc.car.interfaces import CarControllerBase
from opendbc.car.volkswagen import mlbcan, mqbcan, pqcan
from opendbc.car.volkswagen.values import CanBus, CarControllerParams, VolkswagenFlags

VisualAlert = structs.CarControl.HUDControl.VisualAlert
LongCtrlState = structs.CarControl.Actuators.LongControlState


class HCAMitigation:
  """
  Manages HCA fault mitigations for VW/Audi EPS racks:
    * Reduces torque by 1 for a single frame after commanding the same torque value for too long
  """

  def __init__(self, CCP):
    self._max_same_torque_frames = CCP.STEER_TIME_STUCK_TORQUE / (DT_CTRL * CCP.STEER_STEP)
    self._same_torque_frames = 0

  def update(self, apply_torque, apply_torque_last):
    if apply_torque != 0 and apply_torque_last == apply_torque:
      self._same_torque_frames += 1
      if self._same_torque_frames > self._max_same_torque_frames:
        apply_torque -= (1, -1)[apply_torque < 0]
        self._same_torque_frames = 0
    else:
      self._same_torque_frames = 0

    return apply_torque


# Long-hold OK button slow-down (stock ACC only)
OK_HOLD_FRAMES = 30                  # 0.3 s: long enough to ignore a normal OK press in the cluster menu
OK_SLOW_FLOOR = 20 * CV.MPH_TO_MS    # lowest set speed while held, so the car settles at 20 mph
OK_RESUME_MIN_SPEED = 10 * CV.MPH_TO_MS
OK_LEAD = 5 * CV.MPH_TO_MS           # while held, keep the set speed at most this far below real speed
OK_SNAP_GAP = 3 * CV.MPH_TO_MS       # set speed this far above real speed: press SET once to snap it down
OK_TAP_FRAMES = 50                   # 0.5 s between set-speed taps
OK_DOWN_FRAMES = 25                   # 0.25 s between down taps while held (2 mph/s)
OK_TAP_FRAMES_MIN = 15               # fastest tap rate when climbing back
OK_RESUME_MAX_TAPS = 60
DRIVER_GRA_BUTTONS = ("GRA_Abbrechen", "GRA_Tip_Setzen", "GRA_Tip_Hoch", "GRA_Tip_Runter", "GRA_Tip_Wiederaufnahme")


class CarController(CarControllerBase):
  def __init__(self, dbc_names, CP, CP_SP):
    super().__init__(dbc_names, CP, CP_SP)
    self.CCP = CarControllerParams(CP)
    self.CAN = CanBus(CP)
    self.packer_pt = CANPacker(dbc_names[Bus.pt])
    self.aeb_available = not CP.flags & VolkswagenFlags.PQ

    if CP.flags & VolkswagenFlags.PQ:
      self.CCS = pqcan
    elif CP.flags & VolkswagenFlags.MLB:
      self.CCS = mlbcan
    else:
      self.CCS = mqbcan

    self.apply_torque_last = 0
    self.gra_acc_counter_last = None
    self.ok_hold_prev = 0
    self.ok_set_before = 0.
    self.ok_resume = False
    self.ok_resume_taps = 0
    self.ok_tap_frame = -1000
    self.ok_snapped = False
    self.hca_mitigation = HCAMitigation(self.CCP)

  def update(self, CC, CC_SP, CS, now_nanos):
    actuators = CC.actuators
    hud_control = CC.hudControl
    can_sends = []

    # **** Steering Controls ************************************************ #

    if self.frame % self.CCP.STEER_STEP == 0:
      apply_torque = 0
      if CC.latActive:
        new_torque = int(round(actuators.torque * self.CCP.STEER_MAX))
        apply_torque = apply_driver_steer_torque_limits(new_torque, self.apply_torque_last, CS.out.steeringTorque, self.CCP)

      apply_torque = self.hca_mitigation.update(apply_torque, self.apply_torque_last)
      hca_enabled = apply_torque != 0
      self.apply_torque_last = apply_torque
      can_sends.append(self.CCS.create_steering_control(self.packer_pt, self.CAN.pt, apply_torque, hca_enabled))

      if self.CP.flags & VolkswagenFlags.STOCK_HCA_PRESENT:
        # Pacify VW Emergency Assist driver inactivity detection by changing its view of driver steering input torque
        # to the greatest of actual driver input or 2x openpilot's output (1x openpilot output is not enough to
        # consistently reset inactivity detection on straight level roads). See commaai/openpilot#23274 for background.
        ea_simulated_torque = float(np.clip(apply_torque * 2, -self.CCP.STEER_MAX, self.CCP.STEER_MAX))
        if abs(CS.out.steeringTorque) > abs(ea_simulated_torque):
          ea_simulated_torque = CS.out.steeringTorque
        can_sends.append(self.CCS.create_eps_update(self.packer_pt, self.CAN.cam, CS.eps_stock_values, ea_simulated_torque))

    # **** Acceleration Controls ******************************************** #

    if self.CP.openpilotLongitudinalControl:
      if self.frame % self.CCP.ACC_CONTROL_STEP == 0:
        acc_control = self.CCS.acc_control_value(CS.out.cruiseState.available, CS.out.accFaulted, CC.longActive)
        accel = float(np.clip(actuators.accel, self.CCP.ACCEL_MIN, self.CCP.ACCEL_MAX) if CC.longActive else 0)
        stopping = actuators.longControlState == LongCtrlState.stopping
        starting = actuators.longControlState == LongCtrlState.pid and (CS.esp_hold_confirmation or CS.out.vEgo < self.CP.vEgoStopping)
        can_sends.extend(self.CCS.create_acc_accel_control(self.packer_pt, self.CAN.pt, CS.acc_type, CC.longActive, accel,
                                                           acc_control, stopping, starting, CS.esp_hold_confirmation))

      #if self.aeb_available:
      #  if self.frame % self.CCP.AEB_CONTROL_STEP == 0:
      #    can_sends.append(self.CCS.create_aeb_control(self.packer_pt, False, False, 0.0))
      #  if self.frame % self.CCP.AEB_HUD_STEP == 0:
      #    can_sends.append(self.CCS.create_aeb_hud(self.packer_pt, False, False))

    # **** HUD Controls ***************************************************** #

    if self.frame % self.CCP.LDW_STEP == 0:
      hud_alert = 0
      if hud_control.visualAlert in (VisualAlert.steerRequired, VisualAlert.ldw):
        hud_alert = self.CCP.LDW_MESSAGES["laneAssistTakeOver"]
      can_sends.append(self.CCS.create_lka_hud_control(self.packer_pt, self.CAN.pt, CS.ldw_stock_values, CC.latActive,
                                                       CS.out.steeringPressed, hud_alert, hud_control))

    if self.frame % self.CCP.ACC_HUD_STEP == 0 and self.CP.openpilotLongitudinalControl:
      lead_distance = 0
      if hud_control.leadVisible and self.frame * DT_CTRL > 1.0:  # Don't display lead until we know the scaling factor
        lead_distance = 512 if CS.upscale_lead_car_signal else 8
      acc_hud_status = self.CCS.acc_hud_status_value(CS.out.cruiseState.available, CS.out.accFaulted, CC.longActive)
      # FIXME: PQ may need to use the on-the-wire mph/kmh toggle to fix rounding errors
      # FIXME: Detect clusters with vEgoCluster offsets and apply an identical vCruiseCluster offset
      set_speed = hud_control.setSpeed * CV.MS_TO_KPH
      can_sends.append(self.CCS.create_acc_hud_control(self.packer_pt, self.CAN.pt, acc_hud_status, set_speed,
                                                       lead_distance, hud_control.leadDistanceBars))

    # **** Stock ACC Button Controls **************************************** #

    gra_send_ready = self.CP.pcmCruise and CS.gra_stock_values["COUNTER"] != self.gra_acc_counter_last

    # Long-hold OK: lower the set speed while held, then climb back to the earlier set speed on release
    ok_hold = CS.ok_hold_frames
    v_set = CS.out.cruiseState.speed
    driver_gra = any(CS.gra_stock_values[s] for s in DRIVER_GRA_BUTTONS)
    if ok_hold == 0 and self.ok_hold_prev == 0 and not self.ok_resume:
      self.ok_set_before = v_set
    if ok_hold == 0 and self.ok_hold_prev >= OK_HOLD_FRAMES:
      self.ok_resume = True
      self.ok_resume_taps = 0
      carlog.info(f"OK hold released after {self.ok_hold_prev * DT_CTRL:.1f}s, returning to {self.ok_set_before * CV.MS_TO_MPH:.0f} mph")
    self.ok_hold_prev = ok_hold
    if ok_hold == 0:
      self.ok_snapped = False
    if self.ok_resume and (ok_hold > 0 or driver_gra or not CS.out.cruiseState.enabled or CS.out.vEgo < OK_RESUME_MIN_SPEED):
      self.ok_resume = False
    tap_interval = max(OK_TAP_FRAMES_MIN, OK_TAP_FRAMES - 5 * self.ok_resume_taps) if self.ok_resume else OK_DOWN_FRAMES
    ok_tap_ready = (gra_send_ready and CS.out.cruiseState.enabled and not driver_gra and
                    self.frame - self.ok_tap_frame >= tap_interval)

    if gra_send_ready and (CC.cruiseControl.cancel or CC.cruiseControl.resume):
      can_sends.append(self.CCS.create_acc_buttons_control(self.packer_pt, self.CAN.ext, CS.gra_stock_values,
                                                           cancel=CC.cruiseControl.cancel, resume=CC.cruiseControl.resume))
    elif ok_tap_ready and ok_hold >= OK_HOLD_FRAMES and not self.ok_snapped and v_set > CS.out.vEgo + OK_SNAP_GAP:
      # set speed is well above real speed (e.g. stuck behind traffic): SET snaps it to real speed in one press
      can_sends.append(self.CCS.create_acc_buttons_control(self.packer_pt, self.CAN.ext, CS.gra_stock_values, set_speed=True))
      self.ok_tap_frame = self.frame
      self.ok_snapped = True
    elif ok_tap_ready and ok_hold >= OK_HOLD_FRAMES and v_set > max(OK_SLOW_FLOOR, CS.out.vEgo - OK_LEAD) + 0.2:
      can_sends.append(self.CCS.create_acc_buttons_control(self.packer_pt, self.CAN.ext, CS.gra_stock_values, decel=True))
      self.ok_tap_frame = self.frame
    elif ok_tap_ready and self.ok_resume:
      if v_set < self.ok_set_before - 0.3 and self.ok_resume_taps < OK_RESUME_MAX_TAPS:
        can_sends.append(self.CCS.create_acc_buttons_control(self.packer_pt, self.CAN.ext, CS.gra_stock_values, accel=True))
        self.ok_tap_frame = self.frame
        self.ok_resume_taps += 1
      else:
        self.ok_resume = False
        self.ok_set_before = v_set

    new_actuators = actuators.as_builder()
    new_actuators.torque = self.apply_torque_last / self.CCP.STEER_MAX
    new_actuators.torqueOutputCan = self.apply_torque_last

    self.gra_acc_counter_last = CS.gra_stock_values["COUNTER"]
    self.frame += 1
    return new_actuators, can_sends
