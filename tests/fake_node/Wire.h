// A pretend ADPD188BI on the I2C bus: registers that keep what is written, and a new result in slots
// A and B at the rate that has been set. Out of the bus's rules, only the ones that matter are kept.
#pragma once
#include "Arduino.h"

struct FakeSmokeSensor {
  bool there = true, frozen = false;
  uint16_t blue = 2000, infrared = 1500;  // what it sees
  uint16_t reg[128] = {};
  uint32_t resultAt = 0;
  int setUps = 0;

  FakeSmokeSensor() { reset(); }
  void reset() {
    memset(reg, 0, sizeof(reg));
    reg[0x08] = 0x0916;
    reg[0x4B] = 0x2612;
    reg[0x12] = 0x0028;
    resultAt = fakeMs;
  }
  bool runs() const { return reg[0x10] == 2 && (reg[0x4B] & 0x80) && !frozen; }
  void measure() {
    const uint32_t every = reg[0x12] / 8;
    if (!runs() || every == 0 || fakeMs - resultAt < every) return;
    resultAt = fakeMs;
    if (reg[0x5F] & 6) return;
    // Nothing comes out unless the lights are set up
    const bool lit = reg[0x14] == 0x011D && reg[0x23] == 0x3536 && reg[0x22] == 0x3539 && reg[0x31] == 0x040E && reg[0x36] == 0x040E;
    if (reg[0x11] & 0x01) reg[0x64] = lit ? blue : 0, reg[0x00] |= 0x20;
    if (reg[0x11] & 0x20) reg[0x68] = lit ? infrared : 0, reg[0x00] |= 0x40;
  }
  void write(uint8_t r, uint16_t value) {
    if (r == 0x0F) return reset();
    if (r == 0x00) { reg[0] &= ~value; return; }  // writing a 1 clears it
    if (r == 0x10 && value == 2) setUps++, resultAt = fakeMs;
    if (r < 128) reg[r] = value;
  }
};
extern FakeSmokeSensor fakeSensor;

class FakeWire {
 public:
  void setPins(uint8_t, uint8_t) {}
  void setClock(uint32_t) {}
  void begin() { on_ = true; fakeSensor.measure(); }
  void end() { on_ = false; }
  void beginTransmission(uint8_t address) { address_ = address; count_ = 0; }
  void write(uint8_t b) { if (count_ < 4) out_[count_++] = b; }
  uint8_t endTransmission(bool = true) {
    if (!on_ || !fakeSensor.there || address_ != 0x64) return 2;
    register_ = out_[0];
    if (count_ == 3) fakeSensor.write(out_[0], static_cast<uint16_t>(out_[1] << 8 | out_[2]));
    return 0;
  }
  uint8_t requestFrom(uint8_t, uint8_t size) {
    if (!on_ || !fakeSensor.there) return 0;
    left_ = size;
    return size;
  }
  int read() {
    const uint16_t value = fakeSensor.reg[register_ & 127];
    return left_-- == 2 ? value >> 8 : value & 0xFF;
  }
 private:
  bool on_ = false;
  uint8_t address_ = 0, out_[4] = {}, count_ = 0, register_ = 0, left_ = 0;
};
extern FakeWire Wire;
