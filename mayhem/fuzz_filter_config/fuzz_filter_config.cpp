// Fuzzes the value parsing behind the /camera/set_filter service (ob_camera_node.cpp):
// filter_name normalisation and filter_config "name=value" strings checked against a filter's
// config schema. Input: 1 byte type/mode, 2 bytes schema min/max (int8), rest = request string.
#include <cstddef>
#include <cstdint>
#include <exception>
#include <string>
#include "../extract_prelude.h"

using namespace orbbec_camera;

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
  if (size < 3) return -1;
  std::string s(reinterpret_cast<const char *>(data + 3), size - 3);
  OBFilterConfigSchemaItem schema{};
  schema.name = "param";
  schema.type = static_cast<OBFilterConfigValueType>((data[0] & 3) - 1);
  schema.min = static_cast<int8_t>(data[1]);
  schema.max = static_cast<int8_t>(data[2]);
  std::string msg;
  double v = 0;
  try {
    (void)normalizeDepthFilterName(s);
    (void)parseFilterConfigValue(schema, s, v, msg);
    (void)parseFilterConfigDouble(s, v, msg);
    int mode = 0;
    (void)parseDispOutliersSearchMode(s, mode, msg, (data[0] & 4) != 0);
  } catch (const std::exception &) {
  }
  return 0;
}
