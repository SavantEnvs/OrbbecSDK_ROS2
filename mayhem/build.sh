#!/usr/bin/env bash
# Builds the fuzz harnesses (sanitized, DWARF 3), their -standalone reproducers, and the
# known-answer selftest (normal flags). No network is used: only the in-tree OrbbecSDK headers.
set -euo pipefail
[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH
: "${SANITIZER_FLAGS=-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer}"
: "${DEBUG_FLAGS:=-g -gdwarf-3}"
: "${CC:=clang}" ; : "${CXX:=clang++}" ; : "${LIB_FUZZING_ENGINE:=-fsanitize=fuzzer}"
: "${SRC:=/mayhem}"
: "${COVERAGE_FLAGS=}"
export SANITIZER_FLAGS DEBUG_FLAGS CC CXX LIB_FUZZING_ENGINE SRC

cd "$SRC"
bash mayhem/extract.sh
G="$SRC/mayhem/gen"
INC="-I$SRC/mayhem -I$SRC/orbbec_camera/SDK/x64/include"
CXXF="-std=c++17 -O1 $INC"

# 1) The extracted upstream parsers, sanitized, once.
# The fuzzed code needs SanCov edges: -fsanitize=fuzzer-no-link for the libFuzzer object; the
# standalone reproducer links a driver without the SanCov runtime, so it gets a plain object.
$CXX $CXXF $SANITIZER_FLAGS -fsanitize=fuzzer-no-link $DEBUG_FLAGS -c "$G/orbbec_extract.cpp" -o "$G/orbbec_extract_cov.o"
$CXX $CXXF $SANITIZER_FLAGS $DEBUG_FLAGS -c "$G/orbbec_extract.cpp" -o "$G/orbbec_extract.o"
$CXX $SANITIZER_FLAGS $DEBUG_FLAGS -c "$SRC/mayhem/lsan_off.cc" -o "$G/lsan_off.o"
$CC $SANITIZER_FLAGS $DEBUG_FLAGS -c "$STANDALONE_FUZZ_MAIN" -o "$G/standalone_main.o"

# 2) Each harness twice: libFuzzer binary and standalone reproducer.
for t in fuzz_utils_parse fuzz_filter_config; do
  $CXX $CXXF $SANITIZER_FLAGS $DEBUG_FLAGS $LIB_FUZZING_ENGINE "$SRC/mayhem/$t/$t.cpp" \
      "$G/orbbec_extract_cov.o" "$G/lsan_off.o" -o "$SRC/$t"
  $CXX $CXXF $SANITIZER_FLAGS $DEBUG_FLAGS "$SRC/mayhem/$t/$t.cpp" "$G/standalone_main.o" \
      "$G/orbbec_extract.o" "$G/lsan_off.o" -o "$SRC/$t-standalone"
done

# 3) Test oracle with the project's normal flags (no sanitizers).
$CXX $CXXF $COVERAGE_FLAGS "$G/orbbec_extract.cpp" "$SRC/mayhem/selftest.cpp" -o "$SRC/mayhem/gen/selftest"
