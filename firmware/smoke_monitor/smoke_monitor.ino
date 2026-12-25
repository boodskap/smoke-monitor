// Smoke monitor: Seeed XIAO nRF52840 + Wio-SX1262 + an ADPD188BI optical smoke sensor, a buzzer and
// a button.
//
// UNCERTIFIED PROOF OF CONCEPT. It must not replace a certified smoke alarm.
//
// The sensor, the buzzer and the button have a task of their own. So the alarm sounds without the
// receiver, and also while the radio is busy or somebody changes settings over USB. Radio, LoRaWAN
// and settings are in sensor_node.h, which every sensor product shares.
#include "converter.h"
#include "sensor_node.h"
#include "smoke_sensor.h"
#include "smoke_watch.h"

constexpr uint8_t PIN_SDA = D0;
constexpr uint8_t PIN_SCL = D7;
// The buzzer board's signal pin and the button share this line, because the radio leaves only three
// pins free. The program pulls it LOW to sound and otherwise lets go. A press pulls it LOW too, so it
// sounds even if the program has stopped.
constexpr uint8_t PIN_SOUND = D6;
constexpr const char* AIR_FILE = "/clean_air";
constexpr smoke::Light ALARM = {BLUE_ALARM, INFRARED_ALARM};

// What the alarm task has found, for the reports
struct News {
  bool smoke;
  smoke::Fault fault;
  smoke::Light airToLearn;
};
News news = {};
volatile bool learnAsked = false, testAsked = false;  // by the button
volatile bool airChanged = false;                     // learntAir is ready for the alarm task
smoke::Light learntAir = {0, 0};
volatile uint8_t shortBeeps = 0, longBeeps = 0;       // to play when nothing else sounds

News latest() {
  taskENTER_CRITICAL();
  const News copy = news;
  taskEXIT_CRITICAL();
  return copy;
}

// ---------- The alarm's own task ----------

smoke::Watch watch;
SmokeSensor sensor(PIN_SDA, PIN_SCL);
bool sounding = false;
uint32_t testTicksLeft = 0;
uint32_t heldSince = 0;
bool held = false;

void setSound(bool on) {
  if (on == sounding) return;
  sounding = on;
  pinMode(PIN_SOUND, on ? OUTPUT_H0D1 : INPUT_PULLUP);  // pulls LOW, never HIGH
}

void lookAtSensor(uint32_t now) {
  if (airChanged) {
    watch.learn(learntAir);
    airChanged = false;
  }
  smoke::Light light;
  const bool isNew = sensor.read(light) == SmokeSensor::Result::kNew;
  watch.look(isNew ? &light : nullptr, ALARM, now);
  const News found = {watch.smoke(), watch.fault(), watch.airToLearn(now)};
  taskENTER_CRITICAL();
  news = found;
  taskEXIT_CRITICAL();
}

// Can only see the button while the program itself is not sounding the buzzer.
void lookAtButton(uint32_t now) {
  if (sounding) return;
  if (digitalRead(PIN_SOUND) == LOW) {
    if (!held) heldSince = now;
    held = true;
    return;
  }
  if (!held) return;
  held = false;
  if (watch.smoke()) {
    if (!watch.hushed()) watch.hush(now);
  } else if (now - heldSince >= 10000) {
    learnAsked = true;
  } else {
    testTicksLeft = smoke::kPattern;
    testAsked = true;  // also sends a report, which tests the radio
  }
}

// Plays the beeps that answer the button.
bool answering = false;
bool answerNow() {
  static uint8_t left = 0, gap = 0;
  answering = true;
  if (left > 0) return --left, true;
  if (gap > 0) return --gap, false;
  if (longBeeps > 0) {
    longBeeps = longBeeps - 1;
    left = 10;
  } else if (shortBeeps > 0) {
    shortBeeps = shortBeeps - 1;
    left = 1;
  } else {
    return answering = false;
  }
  gap = 3;
  return --left, true;
}

// Returns after how many tenths of a second it wants to run again.
uint32_t alarmTick() {
  static uint32_t tick = 0, lookedAt = 0, batteryAt = 0;
  static bool started = false, batteryLow = false;
  const uint32_t now = millis();
  lookAtButton(now);
  if (!started || tick - lookedAt >= smoke::kLook / smoke::kTick) {
    lookedAt = tick;
    lookAtSensor(now);
  }
  if (!started || tick - batteryAt >= 600) {
    batteryAt = tick;
    batteryLow = withConverter(readBatteryMv) < BATTERY_SAVE_MV;
  }
  started = true;

  const smoke::Condition condition = {watch.smoke(), watch.hushed(), watch.fault(), batteryLow};
  bool sound;
  if (testTicksLeft > 0 && !watch.smoke()) {
    sound = smoke::alarmPattern(smoke::kPattern - testTicksLeft);
    testTicksLeft--;
  } else {
    testTicksLeft = 0;
    sound = smoke::soundNow(condition, tick) || (!watch.smoke() && answerNow());
  }
  setSound(sound && !held);

  const bool allWell = !watch.smoke() && watch.fault() == smoke::Fault::kNone && !batteryLow && !held && testTicksLeft == 0 && !answering && !sounding;
  const uint32_t step = allWell ? smoke::kIdleTicks : 1;
  tick += step;
  return step;
}

// If this task ever stops, the chip starts again after two minutes. Uploading a new program has to
// fit into that time too, because the watchdog goes on through a restart by software.
void startWatchdog() {
  NRF_WDT->CONFIG = WDT_CONFIG_SLEEP_Run << WDT_CONFIG_SLEEP_Pos;
  NRF_WDT->CRV = 120 * 32768 - 1;
  NRF_WDT->RREN = WDT_RREN_RR0_Msk;
  NRF_WDT->TASKS_START = 1;
}

void alarmTask() {
  const uint32_t step = alarmTick();
  NRF_WDT->RR[0] = WDT_RR_RR_Reload;
  delay(step * smoke::kTick);
}

// ---------- What sensor_node.h asks for ----------

News measured = {}, told = {};
bool everTold = false, tellTest = false;
uint32_t toldAt = 0;

void prepareSensor() {
  digitalWrite(PIN_SOUND, LOW);  // for when it is an output
  pinMode(PIN_SOUND, INPUT_PULLUP);
  shortBeeps = 1;  // the buzzer works
}

// Remembers the readings in clean air, if they are steady. Two beeps: done. A long one: not now.
void learnCleanAir() {
  learnAsked = false;
  const smoke::Light air = latest().airToLearn;
  if (air.blue > 0 && writeFile(AIR_FILE, &air, sizeof(air))) {
    learntAir = air;
    airChanged = true;
    shortBeeps = 2;
  } else {
    longBeeps = 1;
  }
}

// Asked every two seconds while the radio rests.
bool reportNow() {
  if (learnAsked) learnCleanAir();
  if (testAsked) {
    testAsked = false;
    tellTest = true;
  }
  const News now = latest();
  if (tellTest || !everTold || now.smoke != told.smoke) return true;
  if ((now.fault == smoke::Fault::kNone) != (told.fault == smoke::Fault::kNone)) return true;
  return now.smoke && millis() - toldAt >= SMOKE_REPEAT_MS;
}

void measure(sensorlink::Report& report, float) {
  measured = latest();
  report.values.add(sensorlink::kSmoke, measured.smoke);
  report.values.add(sensorlink::kSensorFault, measured.fault != smoke::Fault::kNone);
}

void reported(bool delivered) {
  tellTest = false;
  if (!delivered) return;
  told = measured;
  toldAt = millis();
  everTold = true;
}

void setup() {
  beginNode();
  smoke::Light air = {0, 0};
  const auto believable = [](float value) { return value >= smoke::kLeastAir && value <= smoke::kMostAir; };
  if (!readFile(AIR_FILE, &air, sizeof(air)) || !believable(air.blue) || !believable(air.infrared)) air = {0, 0};
  watch.begin(millis(), air);
  startWatchdog();
  Scheduler.startLoop(alarmTask, 1024, TASK_PRIO_NORMAL, "alarm");
}

void loop() { runNode(); }
