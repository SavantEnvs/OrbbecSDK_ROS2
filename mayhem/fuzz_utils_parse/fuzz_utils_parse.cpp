// Fuzzes orbbec_camera's string-to-value parameter parsers (utils.cpp): USB/GMSL port regexes and
// the launch/YAML parameter helpers. The first byte picks the parser, the rest is the string.
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <string>
#include "../extract_prelude.h"

using namespace orbbec_camera;

extern "C" int LLVMFuzzerInitialize(int *, char ***) {
  // The parsers print progress on stdout; silence it (constant, per-process, input independent).
  std::cout.setstate(std::ios::failbit);
  return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  if (size < 1) return -1;
  std::string s(reinterpret_cast<const char *>(data + 1), size - 1);
  try {
    switch (data[0] % 11) {
      case 0: (void)parseUsbPort(s); break;
      case 1: (void)OBFormatFromString(s); break;
      case 2: (void)OBSyncModeFromString(s); break;
      case 3: (void)sampleRateFromString(s); break;
      case 4: (void)fullGyroScaleRangeFromString(s); break;
      case 5: (void)fullAccelScaleRangeFromString(s); break;
      case 6: (void)holeFillingModeFromString(s); break;
      case 7: (void)obStreamTypeFromString(s); break;
      case 8: (void)depthPrecisionLevelFromString(s); break;
      case 9: (void)depthPrecisionFromString(s); break;  // std::stof may throw
      default: (void)obLogSeverityFromString(s); break;
    }
  } catch (const std::exception &) {
  }
  return 0;
}
