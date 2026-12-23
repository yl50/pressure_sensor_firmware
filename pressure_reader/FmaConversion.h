#pragma once
#include <stdint.h>
struct FmaSample {
  uint8_t status;
  uint16_t counts;
  bool valid() const { return status == 0; }
};
inline FmaSample decodeFma(uint8_t high, uint8_t low) {
  return {static_cast<uint8_t>(high >> 6),
          static_cast<uint16_t>(((uint16_t(high) << 8) | low) & 0x3FFFu)};
}
// Example calibration parameters from the archived firmware; verify the actual part number.
inline float countsToForce(uint16_t counts, float minCounts=3276.f,
                           float maxCounts=13107.f, float fullScale=25.f) {
  return (float(counts)-minCounts)*fullScale/(maxCounts-minCounts);
}
