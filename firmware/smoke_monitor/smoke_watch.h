// Turns the readings of the optical smoke sensor into an alarm and faults, and decides when to beep.
// Plain C++ without Arduino, so that it can be tested on a computer. Times are in milliseconds.
//
// The sensor sends blue and infrared light into its smoke chamber. Smoke scatters some of it back.
// The chamber's walls always scatter a little too, and that is how the program can tell that the
// lights and the detector work: without that background the sensor is broken.
#pragma once
#include <math.h>
#include <stdint.h>

namespace smoke {

constexpr uint32_t kSecond = 1000, kMinute = 60000, kHour = 3600000;
constexpr uint32_t kLook = 2 * kSecond;         // the sensor measures this often
constexpr uint32_t kAlarmAfter = 3500;          // three readings in a row
constexpr uint32_t kClearAfter = kMinute;       // clear for this long before the alarm ends
constexpr uint32_t kLostAfter = 20 * kSecond;   // no reading for this long is a fault
constexpr uint32_t kFaultAfter = 10 * kMinute;  // weak or dirty for this long is a fault
constexpr uint32_t kHush = 9 * kMinute;         // how long the button silences an alarm
constexpr uint32_t kSteadyFor = 2 * kMinute;    // before clean air can be learnt

constexpr float kLeastAir = 50, kMostAir = 40000;  // what clean air may give, in counts
constexpr float kWeakPart = 0.4f;      // less than this part of the learnt background is a fault
constexpr float kDriftPart = 0.5f;     // dust may shift clean air by up to this part of the alarm level
constexpr float kDriftHours = 24;      // and takes at least this long to do so, or a slow fire would hide in it
constexpr float kDriftBelow = 0.25f;   // above this part of the alarm level it is no drift

enum class Fault : uint8_t { kNone, kNotLearnt, kNoSensor, kWeak, kDirty };

struct Light {
  float blue, infrared;
};

// True once a condition has lasted long enough.
class Lasting {
 public:
  bool operator()(bool condition, uint32_t now, uint32_t longEnough) {
    if (!condition) return running_ = false;
    if (!running_) since_ = now;
    running_ = true;
    return now - since_ >= longEnough;
  }
 private:
  bool running_ = false;
  uint32_t since_ = 0;
};

// One colour of light: what clean air gives, and how far a reading is above that.
class Colour {
 public:
  void begin(float air) { *this = Colour(); air_ = air; }
  bool learnt() const { return air_ > 0; }
  float value() const { return value_; }

  void look(float value, float alarm, uint32_t sinceLast, uint32_t now) {
    value_ = value;
    alarm_ = alarm;
    if (!any_ || value < lowest_) lowest_ = value;
    if (learnt()) follow(sinceLast);
    if (!any_ || value < steadyLow_) steadyLow_ = value;
    if (!any_ || value > steadyHigh_) steadyHigh_ = value;
    if (!any_ || steadyHigh_ - steadyLow_ > 40 + 0.1f * steadyLow_) startSteady(now);
    any_ = true;
  }
  // 1 is the alarm level. Until clean air has been learnt, the lowest reading so far stands for it.
  float level() const {
    if (!any_) return 0;
    return (value_ - (learnt() ? air_ + drift_ : lowest_)) / alarm_;
  }
  bool weak() const { return learnt() && value_ < kWeakPart * air_; }
  bool dirty() const { return learnt() && drift_ >= 0.99f * kDriftPart * alarm_; }
  // The value to remember for clean air, or 0 when this is not the moment.
  float airToLearn(uint32_t now) const {
    const float middle = (steadyLow_ + steadyHigh_) / 2;
    return any_ && now - steadySince_ >= kSteadyFor && middle >= kLeastAir && middle <= kMostAir ? middle : 0;
  }

 private:
  // Follows slow changes of clean air, by dust, age or temperature. Down ten times as fast as up,
  // because that keeps the sensor alert.
  void follow(uint32_t sinceLast) {
    const float off = value_ - air_ - drift_;
    if (off > kDriftBelow * alarm_) return;
    const float most = kDriftPart * alarm_;
    const float step = most * sinceLast / (kDriftHours * kHour);
    drift_ += off > step ? step : off < -10 * step ? -10 * step : off;
    if (drift_ > most) drift_ = most;
  }
  void startSteady(uint32_t now) {
    steadySince_ = now;
    steadyLow_ = steadyHigh_ = value_;
  }
  float air_ = 0, drift_ = 0, value_ = 0, alarm_ = 1, lowest_ = 0, steadyLow_ = 0, steadyHigh_ = 0;
  uint32_t steadySince_ = 0;
  bool any_ = false;
};

class Watch {
 public:
  void begin(uint32_t now, const Light& air) {
    *this = Watch();
    learn(air);
    readAt_ = now;
  }
  void learn(const Light& air) {
    blue_.begin(air.blue);
    infrared_.begin(air.infrared);
  }

  // One look, about every two seconds. reading is null when the sensor gave nothing new.
  void look(const Light* reading, const Light& alarm, uint32_t now) {
    if (reading) {
      const uint32_t sinceLast = now - readAt_;
      readAt_ = now;
      lost_ = false;
      blue_.look(reading->blue, alarm.blue, sinceLast, now);
      infrared_.look(reading->infrared, alarm.infrared, sinceLast, now);
      judge(now);
    } else if (now - readAt_ >= kLostAfter) {
      lost_ = true;  // stays so until there is a reading, also when the clock starts again at 0
    }
    if (hushed_ && (now - hushedAt_ >= kHush || level() >= 2 * hushedLevel_)) hushed_ = false;
    fault_ = lost_ ? Fault::kNoSensor : weakNow_ ? Fault::kWeak : dirtyNow_ ? Fault::kDirty : !learnt() ? Fault::kNotLearnt : Fault::kNone;
  }

  bool learnt() const { return blue_.learnt() && infrared_.learnt(); }
  bool smoke() const { return smoke_; }
  bool hushed() const { return hushed_; }
  Fault fault() const { return fault_; }
  float level() const { return fmaxf(blue_.level(), infrared_.level()); }

  void hush(uint32_t now) {
    if (!smoke_) return;
    hushed_ = true;
    hushedAt_ = now;
    hushedLevel_ = fmaxf(level(), 1);
  }

  // What to remember for clean air. Both are 0 when this is not the moment.
  Light airToLearn(uint32_t now) const {
    const Light air = {blue_.airToLearn(now), infrared_.airToLearn(now)};
    if (smoke_ || lost_ || air.blue <= 0 || air.infrared <= 0) return {0, 0};
    return air;
  }

 private:
  void judge(uint32_t now) {
    if (!smoke_) {
      smoke_ = high_(level() >= 1, now, kAlarmAfter);
    } else if (clear_(level() < 0.5f, now, kClearAfter)) {
      smoke_ = hushed_ = false;
      high_(false, now, 0);
    }
    weakNow_ = weak_(blue_.weak() || infrared_.weak(), now, kFaultAfter);
    dirtyNow_ = dirty_(blue_.dirty() || infrared_.dirty(), now, kFaultAfter);
  }
  Colour blue_, infrared_;
  uint32_t readAt_ = 0, hushedAt_ = 0;
  float hushedLevel_ = 1;
  bool smoke_ = false, hushed_ = false, lost_ = false, weakNow_ = false, dirtyNow_ = false;
  Fault fault_ = Fault::kNone;
  Lasting high_, clear_, weak_, dirty_;
};

// ---------- Sounds ----------
// Ticks are tenths of a second.

constexpr uint32_t kTick = 100;
constexpr uint32_t kPattern = 40;  // three half-second beeps and a pause: the usual pattern for "fire, get out"
constexpr uint32_t kIdleTicks = 3; // how often to look at the button while all is well

struct Condition {
  bool smoke, hushed;
  Fault fault;
  bool batteryLow;
};

inline bool alarmPattern(uint32_t tick) {
  const uint32_t at = tick % kPattern;
  return at < 30 && at % 10 < 5;
}

inline bool soundNow(const Condition& c, uint32_t tick) {
  if (c.smoke) return c.hushed ? tick % 100 == 0 : alarmPattern(tick);
  const uint32_t inMinute = tick % 600;
  if (c.batteryLow && (inMinute == 0 || inMinute == 3)) return true;
  if (c.fault == Fault::kNotLearnt) return tick % 6000 == 300;
  return c.fault != Fault::kNone && inMinute == 300;
}

}  // namespace smoke
