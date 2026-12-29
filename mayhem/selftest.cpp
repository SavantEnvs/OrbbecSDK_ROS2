// Known-answer tests of the real extracted parsers, built with normal flags (no sanitizers).
#include <cstdio>
#include <cstdlib>
#include "extract_prelude.h"
using namespace orbbec_camera;
static int passed = 0, failed = 0;
#define CHECK(cond) do { if (cond) ++passed; else { ++failed; std::fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #cond); } } while (0)
int main() {
  std::cout.setstate(std::ios::failbit);
  CHECK(parseUsbPort("2-1.2") == "2-1.2");
  CHECK(parseUsbPort("2-1.2-3") == "2-1.2");
  CHECK(parseUsbPort("2-1.2:1.0") == "2-1.2");
  CHECK(parseUsbPort("/sys/devices/pci0000:00/usb2/2-1/2-1.2:1.0") == "2-1.2");
  CHECK(parseUsbPort("gmsl2-1-4") == "gmsl2-4");
  CHECK(parseUsbPort("not a port").empty());
  CHECK(OBFormatFromString("mjpg") == OB_FORMAT_MJPG);
  CHECK(OBFormatFromString("") == OB_FORMAT_UNKNOWN);
  CHECK(OBSyncModeFromString("PRIMARY") == OB_MULTI_DEVICE_SYNC_MODE_PRIMARY);
  CHECK(OBSyncModeFromString("bogus") == OB_MULTI_DEVICE_SYNC_MODE_FREE_RUN);
  std::string r = "1KHZ";
  CHECK(sampleRateFromString(r) == OB_SAMPLE_RATE_1_KHZ);
  std::string g = "250DPS";
  CHECK(fullGyroScaleRangeFromString(g) == OB_GYRO_FS_250dps);
  std::string a = "8g";
  CHECK(fullAccelScaleRangeFromString(a) == OB_ACCEL_FS_8g);
  CHECK(holeFillingModeFromString("FILL_TOP") == OB_HOLE_FILL_TOP);
  CHECK(obStreamTypeFromString("ir_left") == OB_STREAM_IR_LEFT);
  CHECK(depthPrecisionLevelFromString("0.4mm") == OB_PRECISION_0MM4);
  CHECK(depthPrecisionFromString("0.4mm") == 0.4f);
  CHECK(obLogSeverityFromString("warning") == OB_LOG_SEVERITY_WARN);
  CHECK(normalizeDepthFilterName("SpatialFilter") == "SpatialAdvancedFilter");
  CHECK(normalizeDepthFilterName("EnhancedDepth") == "EnhancedDepthFilter");
  CHECK(normalizeDepthFilterName("Other") == "Other");
  std::string msg;
  double v = -1;
  OBFilterConfigSchemaItem si{};
  si.name = "x"; si.type = OB_FILTER_CONFIG_VALUE_TYPE_INT; si.min = 0; si.max = 10;
  CHECK(parseFilterConfigValue(si, " 7 ", v, msg) && v == 7.0);
  CHECK(!parseFilterConfigValue(si, "7.5", v, msg));
  CHECK(!parseFilterConfigValue(si, "11", v, msg));
  si.type = OB_FILTER_CONFIG_VALUE_TYPE_BOOLEAN;
  CHECK(parseFilterConfigValue(si, "TRUE", v, msg) && v == 1.0);
  CHECK(!parseFilterConfigValue(si, "yes", v, msg));
  CHECK(!parseFilterConfigDouble("", v, msg));
  CHECK(parseFilterConfigDouble("2.5", v, msg) && v == 2.5);
  CHECK(!parseFilterConfigDouble("2.5x", v, msg));
  int mode = -2;
  CHECK(parseDispOutliersSearchMode("offset_80", mode, msg, false) && mode == 1);
  CHECK(parseDispOutliersSearchMode("FULL", mode, msg, false) && mode == 0);
  CHECK(parseDispOutliersSearchMode("", mode, msg, true) && mode == -1);
  CHECK(!parseDispOutliersSearchMode("", mode, msg, false));
  std::printf("SELFTEST passed=%d failed=%d\n", passed, failed);
  return failed ? 1 : 0;
}
