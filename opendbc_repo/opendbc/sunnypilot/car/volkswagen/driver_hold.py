"""
Driver-requested slow-down and hold-at-stop for VW MQB with openpilot gas/brake control.

- Hold the right-hand OK wheel button: brake gently, down to a full stop if held long enough.
- Once stopped, stay stopped until the driver presses gas or RES. Never pull away on our own.

This only ever lowers the acceleration openpilot asked for. It never raises it.
"""
from opendbc.car import DT_CTRL, structs
from opendbc.car.carlog import carlog

ButtonType = structs.CarState.ButtonEvent.Type

OK_HOLD_FRAMES = 30     # 0.3 s at 100 Hz: long enough to ignore a normal OK press in the cluster menu
OK_HOLD_MAX_FRAMES = 4000  # 40 s, enough for 80 mph to a stop: ignore a stuck button after this
OK_HOLD_ACCEL = -1.0    # m/s^2, about 2.2 mph per second
OK_HOLD_JERK = 1.5      # m/s^3, how quickly the slow-down builds and fades
STOPPED_SPEED = 0.3     # m/s
STOP_ACCEL = -0.55      # m/s^2, matches CarParams.stopAccel


class DriverHold:
  def __init__(self):
    self.accel_limit: float | None = None
    self.stop_latched = False
    self.needs_release = False  # gas or disengage ends the slow-down until OK is let go

  def reset(self) -> None:
    self.accel_limit = None
    self.stop_latched = False

  def update(self, long_active: bool, ok_hold_frames: int, v_ego: float, standstill: bool, button_events,
             accel: float, stopping: bool, starting: bool) -> tuple[float, bool, bool]:
    """Call every control frame. Returns accel, stopping, starting."""
    if not long_active:  # disengaged, or driver on the gas
      self.reset()
      self.needs_release = ok_hold_frames > 0
      return accel, stopping, starting

    if ok_hold_frames == 0:
      self.needs_release = False
    ok_held = OK_HOLD_FRAMES <= ok_hold_frames < OK_HOLD_MAX_FRAMES and not self.needs_release

    if ok_held:
      # move smoothly to OK_HOLD_ACCEL from wherever we are, including up from harder braking
      limit = min(accel, 0.0) if self.accel_limit is None else self.accel_limit
      step = OK_HOLD_JERK * DT_CTRL
      self.accel_limit = max(limit - step, OK_HOLD_ACCEL) if limit > OK_HOLD_ACCEL else min(limit + step, OK_HOLD_ACCEL)
    elif self.accel_limit is not None:
      self.accel_limit += OK_HOLD_JERK * DT_CTRL
      if self.accel_limit >= accel:
        self.accel_limit = None

    if self.accel_limit is not None:
      accel = min(accel, self.accel_limit)

    if any(b.type == ButtonType.resumeCruise and b.pressed for b in button_events):
      self.stop_latched = False
    elif not self.stop_latched and ((stopping and standstill) or (ok_held and v_ego < STOPPED_SPEED)):
      self.stop_latched = True
      carlog.info("Hold at stop: waiting for gas or RES")

    if self.stop_latched:
      return min(accel, STOP_ACCEL), True, False
    return accel, stopping, starting
