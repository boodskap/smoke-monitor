// Talks to an Analog Devices ADPD188BI optical smoke sensor over I2C.
//
// The sensor measures by itself every two seconds: 14 short flashes of blue light in its slot A, 14
// of infrared in its slot B. The register values are those that MikroElektronika's driver for its
// Smoke 2 Click board uses (MIT license), except for the slower rate and both slots being on.
#pragma once
#include <Arduino.h>
#include <Wire.h>

#include "smoke_watch.h"

class SmokeSensor {
 public:
  enum class Result : uint8_t { kNew, kNothingNew, kFailed };

  SmokeSensor(uint8_t sda, uint8_t scl) : sda_(sda), scl_(scl) {}

  // Fetches the latest measurement. Sets the sensor up first if that is needed, also after it has
  // lost its settings. Never waits for a sensor that is not there.
  Result read(smoke::Light& light) {
    if (!linesFree()) {
      ready_ = false;
      return Result::kFailed;
    }
    Wire.setPins(sda_, scl_);
    Wire.begin();
    Wire.setClock(400000);
    const Result result = ready_ ? fetch(light) : setUp() ? Result::kNothingNew : Result::kFailed;
    ready_ = result != Result::kFailed;
    Wire.end();
    return result;
  }

 private:
  static constexpr uint8_t kAddress = 0x64;
  static constexpr uint8_t kStatus = 0x00, kId = 0x08, kReset = 0x0F, kMode = 0x10, kRate = 0x12, kClock = 0x4B, kHold = 0x5F, kSlotA = 0x64, kSlotB = 0x68;
  static constexpr uint16_t kIdle = 0, kProgram = 1, kRun = 2;
  static constexpr uint16_t kBothNew = 0x0060;  // in kStatus: slots A and B have a new result
  static constexpr uint16_t kRateValue = 8 * smoke::kLook;  // 32 kHz clock, divided by 4 times this

  // A wire that is held low would make Wire wait for ever.
  bool linesFree() {
    pinMode(sda_, INPUT_PULLUP);
    pinMode(scl_, INPUT_PULLUP);
    delayMicroseconds(50);
    return digitalRead(sda_) == HIGH && digitalRead(scl_) == HIGH;
  }
  bool write(uint8_t reg, uint16_t value) {
    Wire.beginTransmission(kAddress);
    Wire.write(reg);
    Wire.write(static_cast<uint8_t>(value >> 8));
    Wire.write(static_cast<uint8_t>(value & 0xFF));
    return Wire.endTransmission() == 0;
  }
  bool get(uint8_t reg, uint16_t& value) {
    Wire.beginTransmission(kAddress);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0 || Wire.requestFrom(kAddress, static_cast<uint8_t>(2)) != 2) return false;
    value = static_cast<uint16_t>(Wire.read()) << 8;
    value |= static_cast<uint16_t>(Wire.read());
    return true;
  }

  bool setUp() {
    static const uint16_t settings[][2] = {
        {0x01, 0x019F},  // no interrupt pin, slots A and B flagged
        {0x11, 0x3021},  // slots A and B on, nothing into the FIFO
        {kRate, kRateValue},
        {0x14, 0x011D},  // slot A: blue light. Slot B: infrared light. Both detectors together
        {0x15, 0x0000}, {0x17, 0x0009}, {0x18, 0x0000}, {0x19, 0x3FFF}, {0x1A, 0x3FFF}, {0x1B, 0x3FFF},
        {0x1D, 0x0009}, {0x1E, 0x0000}, {0x1F, 0x3FFF}, {0x20, 0x3FFF}, {0x21, 0x3FFF},
        {0x22, 0x3539}, {0x23, 0x3536}, {0x24, 0x1530}, {0x25, 0x630C},  // currents of the lights
        {0x30, 0x0320}, {0x31, 0x040E}, {0x35, 0x0320}, {0x36, 0x040E},  // 14 flashes of 3 us each
        {0x39, 0x22F0}, {0x3B, 0x22F0}, {0x3C, 0x31C6},
        {0x42, 0x1C34}, {0x43, 0xADA5}, {0x44, 0x1C34}, {0x45, 0xADA5}, {0x54, 0x0AA0}, {0x58, 0x0544},
        {kHold, 0x0000},
    };
    uint16_t id = 0, clock = 0;
    if (!get(kId, id) || (id & 0xFF) != 0x16) return false;
    write(kReset, 1);  // it may not answer this one
    delay(20);
    // The slow clock has to run before it can change its mode
    if (!get(kClock, clock) || !write(kClock, clock | 0x0080) || !write(kMode, kProgram)) return false;
    for (const auto& item : settings) {
      if (!write(item[0], item[1])) return false;
    }
    skip_ = 2;  // the first results after a start may be wrong
    return write(kMode, kRun);
  }

  Result fetch(smoke::Light& light) {
    uint16_t mode = 0, rate = 0, status = 0, blue = 0, infrared = 0;
    // After a dip of its supply the sensor forgets its settings
    if (!get(kMode, mode) || !get(kRate, rate) || mode != kRun || rate != kRateValue) return Result::kFailed;
    if (!get(kStatus, status)) return Result::kFailed;
    if ((status & kBothNew) != kBothNew) return Result::kNothingNew;
    const bool good = write(kHold, 0x0006) && get(kSlotA, blue) && get(kSlotB, infrared);
    if (!write(kHold, 0x0000) || !write(kStatus, kBothNew) || !good) return Result::kFailed;
    if (skip_ > 0) {
      skip_--;
      return Result::kNothingNew;
    }
    light = {static_cast<float>(blue), static_cast<float>(infrared)};
    return Result::kNew;
  }

  uint8_t sda_, scl_;
  bool ready_ = false;
  uint8_t skip_ = 0;
};
