// Runs the sketch itself against a pretend sensor, button and radio link: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "smoke_monitor.ino"

uint32_t fakeMs = 0;
FakePower fakePower = {1};
FakeConverter fakeConverter = {0};
FakeWatchdog fakeWatchdog = {};
FakeScheduler Scheduler;
FakeSmokeSensor fakeSensor;
FakeWire Wire;
uint16_t fakeBatteryMv = 4100;
float fakeFile[2] = {0, 0};

static bool pressed = false, busStuck = false, drivenLow = false, latchHigh = false;
static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

void digitalWrite(uint8_t pin, uint8_t level) { if (pin == PIN_SOUND) latchHigh = level != LOW; }
void pinMode(uint8_t pin, uint8_t mode) {
  if (pin != PIN_SOUND) return;
  CHECK(mode == INPUT_PULLUP || mode == OUTPUT_H0D1);  // may never drive the button's line HIGH
  drivenLow = mode == OUTPUT_H0D1 && !latchHigh;
}
int digitalRead(uint8_t pin) {
  if (pin == PIN_SOUND) return drivenLow || pressed ? LOW : HIGH;
  return pin == PIN_SDA && busStuck ? LOW : HIGH;
}
static bool buzzing() { return drivenLow; }  // by the program. A press sounds it as well

struct Told { int smoke, fault; };
static std::vector<Told> heard;
static bool listening = true;
static uint32_t roundAt = 0;
static long sounded = 0, starts = 0, tenths = 0;

static void round() {
  sensorlink::Report r;
  measure(r, 25);
  CHECK(r.values.list[0].code == sensorlink::kSmoke);
  if (listening) heard.push_back({r.values.get(sensorlink::kSmoke, 9), r.values.get(sensorlink::kSensorFault, 9)});
  reported(listening);
  roundAt = millis();
}
static void run(uint32_t ms) {
  const uint32_t start = millis();
  static uint32_t askedAt = 0;
  while (millis() - start < ms) {
    const bool before = buzzing();
    const uint32_t step = alarmTick();
    CHECK(step >= 1 && step <= 3);
    sounded += buzzing() ? step : 0;
    starts += buzzing() && !before;
    tenths += step;
    // As sensor_node.h does: asks every two seconds, waits 5 s between reports, and reports every hour
    if (millis() - askedAt >= 2000) {
      askedAt = millis();
      if ((reportNow() && millis() - roundAt >= 5000) || millis() - roundAt >= 3600000) round();
    }
    delay(step * smoke::kTick);
  }
}
static void forget() { heard.clear(); sounded = starts = tenths = 0; }
static void press(uint32_t ms) { pressed = true; run(ms); pressed = false; run(400); }
static void see(int blue, int infrared) { fakeSensor.blue = blue; fakeSensor.infrared = infrared; }
static void restart(float blue, float infrared) {
  watch = smoke::Watch();
  watch.begin(millis(), {blue, infrared});
  sensor = SmokeSensor(PIN_SDA, PIN_SCL);
  news = told = measured = {};
  everTold = false;
  fakeSensor.reset();
  forget();
}

int main() {
  using smoke::kMinute;
  using smoke::kHour;
  using smoke::Fault;

  // First time on: one beep, and it says that it does not know clean air yet
  setup();
  run(kMinute);
  CHECK(starts == 2 && fakeSensor.setUps == 1);  // the start, and the first reminder
  CHECK(heard.back().smoke == 0 && heard.back().fault == 1);
  // It does not warn properly yet, but smoke that comes later sounds all the same
  see(2700, 1700); forget(); run(12000);
  CHECK(watch.smoke() && heard.back().smoke == 1);
  see(2000, 1500); run(90000);
  CHECK(!watch.smoke());
  // Does not learn from unsteady air
  see(2350, 1500); run(20000); see(2000, 1500); run(4000);
  press(11000); run(6000);
  CHECK(!watch.learnt() && fakeFile[0] == 0);
  run(5 * kMinute); forget();
  press(11000); run(6000);
  CHECK(watch.learnt() && fabsf(fakeFile[0] - 2000) < 1 && fabsf(fakeFile[1] - 1500) < 1);
  CHECK(heard.back().fault == 0);
  // All is well: silent, one report an hour
  run(kMinute); forget(); run(24 * kHour);
  CHECK(starts == 0 && heard.size() >= 23 && heard.size() <= 25);

  // Smoke in blue light only: sounds and is told within ten seconds, in threes, told every two minutes
  forget(); see(2700, 1550); run(8000);
  CHECK(watch.smoke() && heard.size() == 1 && heard[0].smoke == 1);
  run(4000); forget(); run(40000);
  CHECK(starts >= 29 && starts <= 31 && sounded >= 145 && sounded <= 155);
  forget(); run(10 * kMinute);
  CHECK(heard.size() >= 4 && heard.size() <= 6);
  // Silenced for nine minutes, with a chirp every ten seconds. The press may come while it beeps
  press(1000);
  CHECK(watch.hushed());
  run(3000); forget(); run(8 * kMinute);
  CHECK(starts >= 47 && starts <= 49 && sounded == starts && heard.back().smoke == 1);
  run(70000); forget(); run(10000);
  CHECK(sounded > 30);
  // Silenced, but the smoke gets much thicker: sounds again
  press(1000); run(3000); CHECK(watch.hushed());
  see(4000, 2500); run(5000); forget(); run(10000);
  CHECK(sounded > 30);
  // Clear for a minute: over
  see(2000, 1500); run(55000); CHECK(watch.smoke());
  run(12000); CHECK(!watch.smoke() && heard.back().smoke == 0);
  run(5000); forget(); run(10 * kMinute); CHECK(sounded == 0);

  // Infrared alone is enough too. A puff of two seconds is no alarm
  see(2000, 1950); run(8000); CHECK(watch.smoke());
  see(2000, 1500); run(70000); CHECK(!watch.smoke());
  see(9000, 9000); run(2000); see(2000, 1500); run(10000); CHECK(!watch.smoke());
  // A reading at the end of the scale is smoke
  see(65535, 65535); run(8000); CHECK(watch.smoke());
  see(2000, 1500); run(70000); CHECK(!watch.smoke());

  // A fire that smoulders for five hours before it gets thick is not taken for dust
  for (int i = 0; i <= 300; i++) { see(2000 + i * 5 / 2, 1500 + i / 2); run(kMinute); }
  CHECK(watch.smoke());
  see(2000, 1500); run(24 * kHour); CHECK(!watch.smoke());

  // Nobody listens: it sounds all the same
  listening = false; forget(); see(3000, 2200); run(kMinute);
  CHECK(sounded > 200 && heard.empty());
  // The sensor dies in the middle of an alarm: goes on sounding
  fakeSensor.there = false; run(kMinute); forget(); run(kMinute);
  CHECK(sounded > 200 && watch.fault() == Fault::kNoSensor);
  fakeSensor.there = true; listening = true; see(2000, 1500); run(2 * kMinute);
  CHECK(!watch.smoke() && watch.fault() == Fault::kNone && heard.back().fault == 0);

  // Sensor pulled off, frozen, or its wire shorted: a fault within half a minute, a chirp each minute
  for (int kind = 0; kind < 3; kind++) {
    forget();
    (kind == 0 ? fakeSensor.there : kind == 1 ? fakeSensor.frozen : busStuck) = kind != 0;
    run(30000);
    CHECK(heard.back().fault == 1 && heard.back().smoke == 0);
    forget(); run(10 * kMinute);
    CHECK(starts == 10);
    fakeSensor.there = true; fakeSensor.frozen = busStuck = false;
    run(30000);
    CHECK(heard.back().fault == 0);
  }
  // It forgets its settings after a dip in its supply: set up again, no alarm, no fault
  const int before = fakeSensor.setUps;
  fakeSensor.reset(); run(30000);
  CHECK(fakeSensor.setUps == before + 1 && watch.fault() == Fault::kNone && !watch.smoke());

  // The background fades: a light or the detector is failing
  see(700, 1500); run(11 * kMinute); CHECK(watch.fault() == Fault::kWeak);
  see(2000, 1500); run(kMinute); CHECK(watch.fault() == Fault::kNone);
  run(24 * kHour);
  // Dust settles over 40 days: no alarm, first followed and then a fault that asks for cleaning
  bool alarmed = false;
  for (int day = 0; day <= 40; day++) { see(2000 + 10 * day, 1500 + 4 * day); run(24 * kHour); alarmed |= watch.smoke(); }
  CHECK(!alarmed && watch.fault() == Fault::kDirty);
  // Still warns of smoke, and after cleaning all is well again
  see(3200, 2300); run(8000); CHECK(watch.smoke());
  see(2000, 1500); run(24 * kHour); CHECK(!watch.smoke() && watch.fault() == Fault::kNone);

  // Low battery: two chirps a minute, never none, and the alarm works
  fakeBatteryMv = 3500; run(kMinute + 5000); forget(); run(10 * kMinute);
  CHECK(starts >= 19 && starts <= 21);
  fakeBatteryMv = 3200; see(3000, 2200); run(12000); forget(); run(12000);
  CHECK(sounded > 40);
  fakeBatteryMv = 4100; see(2000, 1500); run(3 * kMinute);

  // The button: a press sounds one round of the alarm and sends a report
  forget(); press(1000); run(9000);
  CHECK(starts == 3 && heard.size() == 1 && heard[0].smoke == 0);
  // It cannot learn while there is smoke
  see(3000, 2200); run(kMinute); const float learnt = fakeFile[0];
  press(11000); run(5000); CHECK(fakeFile[0] == learnt && watch.smoke());
  see(2000, 1500); run(2 * kMinute);

  // Restarted in the middle of a fire: sounds again at once, because it remembers clean air
  see(3000, 2200); restart(2000, 1500); run(15000);
  CHECK(watch.smoke() && heard.back().smoke == 1);
  see(2000, 1500); run(2 * kMinute); CHECK(!watch.smoke());

  // The chip's clock starts again at 0 after 49.7 days
  fakeMs = 0xFFFFFFFFu - 20000; roundAt = fakeMs; fakeSensor.resultAt = fakeMs; run(15000);
  see(3000, 2200); run(5 * kMinute); CHECK(watch.smoke() && watch.fault() == Fault::kNone);
  see(2000, 1500); run(2 * kMinute); CHECK(!watch.smoke());

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
