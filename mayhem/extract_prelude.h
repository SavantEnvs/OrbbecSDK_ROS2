// Minimal environment for the functions copied by extract.sh: the real OrbbecSDK headers (enums,
// OBFilterConfigSchemaItem) plus no-op stand-ins for the ROS logging macros they call.
#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>
#include <iterator>
#include <regex>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>
#include "libobsensor/ObSensor.hpp"
namespace rclcpp {
struct Logger {};
inline Logger get_logger(const char *) { return Logger{}; }
}  // namespace rclcpp
#define RCLCPP_ERROR_STREAM(logger, msg) ((void)(logger))
#define RCLCPP_WARN_STREAM(logger, msg) ((void)(logger))
namespace orbbec_camera {
std::string parseUsbPort(const std::string &line);
OBFormat OBFormatFromString(const std::string &format);
OBMultiDeviceSyncMode OBSyncModeFromString(const std::string &mode);
OB_SAMPLE_RATE sampleRateFromString(std::string &sample_rate);
OB_GYRO_FULL_SCALE_RANGE fullGyroScaleRangeFromString(std::string &full_scale_range);
OBAccelFullScaleRange fullAccelScaleRangeFromString(std::string &full_scale_range);
OBHoleFillingMode holeFillingModeFromString(const std::string &hole_filling_mode);
OBStreamType obStreamTypeFromString(const std::string &stream_type);
OB_DEPTH_PRECISION_LEVEL depthPrecisionLevelFromString(const std::string &s);
float depthPrecisionFromString(const std::string &s);
OBLogSeverity obLogSeverityFromString(const std::string_view &log_level);
std::string normalizeDepthFilterName(const std::string &filter_name);
bool parseFilterConfigDouble(const std::string &raw_value, double &parsed_value,
                             std::string &message);
bool parseFilterConfigValue(const OBFilterConfigSchemaItem &schema, const std::string &raw_value,
                            double &parsed_value, std::string &message);
bool parseDispOutliersSearchMode(const std::string &raw_value, int &search_mode,
                                 std::string &message, bool allow_sdk_default);
}  // namespace orbbec_camera
