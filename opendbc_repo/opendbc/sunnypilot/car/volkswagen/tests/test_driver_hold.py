"""Hold OK to slow down, and hold at a stop until gas or RES (VW MQB)."""
import unittest
from types import SimpleNamespace

from opendbc.can import CANParser
from opendbc.car import DT_CTRL, gen_empty_fingerprint, structs
from opendbc.car.volkswagen.interface import CarInterface
from opendbc.car.volkswagen.values import CAR
from opendbc.safety.tests.libsafety import libsafety_py
from opendbc.sunnypilot.car.volkswagen.driver_hold import DriverHold, OK_HOLD_ACCEL, OK_HOLD_FRAMES, OK_HOLD_JERK, OK_HOLD_MAX_FRAMES

ButtonType = structs.CarState.ButtonEvent.Type
LongCtrlState = structs.CarControl.Actuators.LongControlState
RES = SimpleNamespace(type=ButtonType.resumeCruise, pressed=True)


class TestDriverHold(unittest.TestCase):
  def setUp(self):
    self.h = DriverHold()

  def step(self, n=1, active=True, ok=0, v=20., still=False, events=(), accel=0.5, stopping=False, starting=False):
    for _ in range(n):
      out = self.h.update(active, ok, v, still, events, accel, stopping, starting)
    return out

  def test_transparent_when_unused(self):
    for accel in (-3.5, -1., 0., 2.):
      self.assertEqual(self.step(accel=accel), (accel, False, False))

  def test_short_press_ignored(self):
    for ok in range(1, OK_HOLD_FRAMES):
      self.assertEqual(self.step(ok=ok)[0], 0.5)

  def test_hold_slows_smoothly_and_releases_smoothly(self):
    last = 0.
    for _ in range(200):
      a = self.step(ok=50)[0]
      self.assertLessEqual(abs(a - last), OK_HOLD_JERK * DT_CTRL + 1e-6)
      last = a
    self.assertAlmostEqual(last, OK_HOLD_ACCEL)
    for _ in range(200):
      a = self.step()[0]
      self.assertLessEqual(a - last, OK_HOLD_JERK * DT_CTRL + 1e-6)
      last = a
    self.assertEqual(last, 0.5)

  def test_never_weakens_braking(self):
    for accel in (-3.5, -2., -1.):
      self.h.reset()
      self.assertEqual(self.step(300, ok=50, accel=accel)[0], accel)

  def test_eases_off_after_hard_braking_ends(self):
    self.step(100, ok=50, accel=-3.)
    self.assertAlmostEqual(self.step(200, ok=50, accel=0.)[0], OK_HOLD_ACCEL)

  def test_gas_ends_hold_until_button_released(self):
    self.step(200, ok=50)
    self.step(active=False, ok=50)
    self.assertEqual(self.step(300, ok=50)[0], 0.5)
    self.step(ok=0)
    self.assertAlmostEqual(self.step(300, ok=50)[0], OK_HOLD_ACCEL)

  def test_stuck_button_times_out(self):
    self.step(200, ok=50)
    self.assertEqual(self.step(300, ok=OK_HOLD_MAX_FRAMES)[0], 0.5)

  def test_stays_stopped_until_res(self):
    self.step(v=0., still=True, stopping=True)
    accel, stopping, starting = self.step(500, v=0., still=True, accel=1., starting=True)
    self.assertLess(accel, 0)
    self.assertTrue(stopping)
    self.assertFalse(starting)
    self.assertEqual(self.step(v=0., still=True, accel=1., starting=True, events=[RES]), (1., False, True))
    self.assertEqual(self.step(v=0., still=True, accel=1., starting=True), (1., False, True))

  def test_stays_stopped_until_gas(self):
    self.step(v=0., still=True, stopping=True)
    self.step(active=False, v=0., still=True)  # gas pedal drops longActive
    self.assertEqual(self.step(v=2., accel=1.), (1., False, False))

  def test_res_at_red_light_does_not_go(self):
    self.step(v=0., still=True, stopping=True)
    self.assertTrue(self.step(v=0., still=True, stopping=True, accel=-0.5, events=[RES])[1])
    self.step(v=0., still=True, stopping=True, accel=-0.5)  # still red on the next frame
    self.assertTrue(self.step(v=0., still=True, accel=1., starting=True)[1])


class TestClosedLoop(unittest.TestCase):
  """Real CarController and real panda safety code, driving a toy car."""

  def setUp(self):
    fp = gen_empty_fingerprint()
    fp[0] |= {0xAD: 8, 0x30F: 8, 0x6B8: 8}
    fp[1] |= {0xFD: 8, 0xB2: 8}
    self.CP = CarInterface.get_params(CAR.VOLKSWAGEN_ATLAS_MK1, fp, [], alpha_long=True, is_release=False, docs=False)
    self.CP_SP = CarInterface.get_params_sp(self.CP, CAR.VOLKSWAGEN_ATLAS_MK1, fp, [], alpha_long=True, is_release_sp=False, docs=False)
    self.assertTrue(self.CP.openpilotLongitudinalControl)
    self.CI = CarInterface(self.CP, self.CP_SP)
    self.CI.update([(0, [])])
    self.safety = libsafety_py.libsafety
    cfg = self.CP.safetyConfigs[-1]
    self.safety.set_safety_hooks(cfg.safetyModel.raw, cfg.safetyParam)
    self.safety.init_tests()
    self.safety.set_controls_allowed(1)
    self.parser = CANParser("vw_mqb", [("ACC_06", 50), ("ACC_07", 50)], 0)
    self.v, self.t = 20., 0

  def drive(self, seconds, want=0.5, state=LongCtrlState.pid, ok=False, events=(), active=True):
    CS = self.CI.CS
    for i in range(round(seconds / DT_CTRL)):
      CS.ok_hold_frames = CS.ok_hold_frames + 1 if ok else 0
      out = structs.CarState()
      out.vEgo = out.vEgoRaw = self.v
      out.standstill = self.v == 0
      out.cruiseState.available = True
      out.buttonEvents = [structs.CarState.ButtonEvent(type=e, pressed=True) for e in events] if i == 0 else []
      CS.out = out
      CS.esp_hold_confirmation = self.v == 0
      CC = structs.CarControl()
      CC.enabled = True
      CC.longActive = active
      CC.actuators.accel = want
      CC.actuators.longControlState = state
      self.t += int(DT_CTRL * 1e9)
      _, sends = self.CI.CC.update(CC.as_reader(), structs.CarControlSP(), CS, self.t)
      for addr, dat, bus in sends:
        self.assertNotEqual(addr, 0x12B, "must not press cruise buttons with openpilot gas/brake")
        self.assertTrue(self.safety.safety_tx_hook(libsafety_py.make_CANPacket(addr, bus, dat)), hex(addr))
      self.parser.update([self.t, [(a, d, b) for a, d, b in sends]])
      acc6 = self.parser.vl["ACC_06"]
      a = acc6["ACC_Sollbeschleunigung_02"] if active else 0.
      go = acc6["ACC_Anfahren"] or self.v > 0
      self.v = max(0., self.v + (a if (a < 0 or go) else 0.) * DT_CTRL)
    return acc6

  def test_ok_hold_slows_below_20_mph_to_a_stop_and_stays(self):
    self.drive(1)
    v0 = self.v
    self.drive(5, ok=True)
    self.assertLess(self.v, v0 - 3)
    self.drive(25, ok=True)
    self.assertEqual(self.v, 0)
    acc6 = self.drive(20, want=1.)  # released, light turns green: must not creep
    self.assertEqual(self.v, 0)
    self.assertTrue(acc6["ACC_Anhalten"])
    self.assertFalse(acc6["ACC_Anfahren"])
    self.drive(3, want=1., events=[ButtonType.resumeCruise])
    self.assertGreater(self.v, 1)

  def test_release_picks_speed_back_up(self):
    self.drive(5, ok=True)
    slow = self.v
    self.drive(5)
    self.assertGreater(self.v, slow)

  def test_stop_for_traffic_then_gas(self):
    self.drive(12, want=-2.)
    self.drive(1, want=-0.5, state=LongCtrlState.stopping)
    self.assertEqual(self.v, 0)
    self.drive(10, want=1.)
    self.assertEqual(self.v, 0)
    self.drive(0.5, active=False)  # driver on the gas
    self.v = 2.
    self.drive(2, want=1.)
    self.assertGreater(self.v, 3)


if __name__ == "__main__":
  unittest.main()
