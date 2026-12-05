#!/bin/bash
# build.sh: compile every C++ program of code/ into bin/ (bin/checks_libs/ for the library checks).
# Run from anywhere: ./build.sh. Stops at the first error. Compiler used for the paper: g++ 13.3.0
# (Ubuntu 13.3.0-6ubuntu2~24.04.1), Ubuntu 24.04, x86-64.
#
# First run code/fetch_third_party.sh: it downloads the third-party sources (not distributed here) and
# generates the three headers that some programs include (realsort_copies.h, sort_patch_copies.h,
# libcxx_introsort_copy.h). This script stops if one of them is missing.
#
# Flags: -O2 -std=c++17, plus -fopenmp where the source uses OpenMP, with these exceptions:
#   rec, rec_v2, sedgewick_check: g++ -O2 (GNU dialect; sedgewick_check uses __float128 and -lquadmath);
#   equal_keys, timing, sort_patch_test, d1_equal_keys_check: -std=c++20 (sort_patch_copies.h needs C++20);
#   sort_patch_test: also a debug build with -O1 -D_GLIBCXX_DEBUG.
#
# depth and cmp_check (Section 7.1, Appendix G) also include gcc13_introsort_copy.h and msvc_sort_copy.h,
# hand-written copies of GCC 13.3 and MSVC STL code that are not distributed (README.md). Without them
# these two programs are skipped (with a message, not an error).
#
# libc++ build of cmp_check (bin/checks_libs/cmp_check_libcxx): it needs the Android NDK r28 libc++ 19
# headers, used header-only with clang++ 18. To build it, download the Linux NDK r28 zip from
# https://developer.android.com/ndk/downloads (android-ndk-r28-linux.zip), unzip it anywhere, and set
#   LIBCXX_INCLUDE=<ndk>/toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr/include/c++/v1
# before running this script. Without LIBCXX_INCLUDE that build is skipped. The clang command below is
# reconstructed from the binary used for the paper (clang 18; symbols in std::__ndk1; not linked to
# libstdc++) and has not been run with this script.
set -euo pipefail
TOP=$(cd "$(dirname "$0")" && pwd)
cd "$TOP"
for h in code/sim/realsort_copies.h code/patch/sort_patch_copies.h code/checks_libs/libcxx_introsort_copy.h; do
  if [ ! -f "$h" ]; then
    echo "build.sh: $h is missing; run code/fetch_third_party.sh first (README.md)"; exit 1
  fi
done
mkdir -p bin bin/checks_libs
echo "compiler: $(g++ --version | head -n 1)"
n=0
b() { echo "+ $*"; "$@"; n=$((n + 1)); }

# code/sim
b g++ -O2 -std=c++17 -fopenmp   -o bin/cmpstat_v2         code/sim/cmpstat_v2.cpp
b g++ -O2 -std=c++17 -fopenmp   -o bin/cmpstat_v2_cont    code/sim/cmpstat_v2_cont.cpp
b g++ -O2 -std=c++17 -fopenmp   -o bin/fb_v2              code/sim/fb_v2.cpp
b g++ -O2 -std=c++17 -fopenmp   -o bin/hazard_v2          code/sim/hazard_v2.cpp
b g++ -O2 -std=c++17 -fopenmp   -o bin/height_model_v2    code/sim/height_model_v2.cpp
b g++ -O2 -std=c++17            -o bin/hist               code/sim/hist.cpp
b g++ -O2 -std=c++17            -o bin/introsort_depth_v2 code/sim/introsort_depth_v2.cpp
b g++ -O2 -std=c++17 -fopenmp   -o bin/kernel             code/sim/kernel.cpp
b g++ -O2 -std=c++17 -fopenmp   -o bin/leafstat_v2        code/sim/leafstat_v2.cpp
b g++ -O2 -std=c++17            -o bin/realsort           code/sim/realsort.cpp
b g++ -O2 -std=c++17            -o bin/realsort_v2        code/sim/realsort_v2.cpp
b g++ -O2                       -o bin/rec                code/sim/rec.cpp
b g++ -O2                       -o bin/rec_v2             code/sim/rec_v2.cpp
b g++ -O2 -std=c++20 -fopenmp   -o bin/equal_keys         code/sim/equal_keys.cpp
b g++ -O2 -std=c++20            -o bin/timing             code/sim/timing.cpp
# code/verify
b g++ -O2 -std=c++17 -fopenmp   -o bin/tree_enum          code/verify/tree_enum.cpp
# code/sedgewick
b g++ -O2                       -o bin/sedgewick_check    code/sedgewick/sedgewick_check.cpp -lquadmath
# code/patch
b g++ -std=c++20 -O2 -Wall -Wextra                  -o bin/sort_patch_test     code/patch/sort_patch_test.cpp
b g++ -std=c++20 -O1 -Wall -Wextra -D_GLIBCXX_DEBUG -o bin/sort_patch_test_dbg code/patch/sort_patch_test.cpp
b g++ -std=c++20 -O2 -Wall -Wextra                  -o bin/d1_equal_keys_check code/patch/d1_equal_keys_check.cpp
# code/checks_libs
if [ -f code/checks_libs/gcc13_introsort_copy.h ]; then
  b g++ -O2 -std=c++17          -o bin/checks_libs/cmp_check_libstdcxx code/checks_libs/cmp_check.cpp
  if [ -n "${LIBCXX_INCLUDE:-}" ]; then
    echo "clang: $(clang++ --version | head -n 1)"
    b clang++ -O2 -std=c++17 -nostdinc++ -isystem "$LIBCXX_INCLUDE" -nostdlib++ \
              -o bin/checks_libs/cmp_check_libcxx code/checks_libs/cmp_check.cpp -lm
  else
    echo "SKIPPED bin/checks_libs/cmp_check_libcxx: LIBCXX_INCLUDE not set (NDK r28 libc++ 19 headers; see the comment at the top)"
  fi
else
  echo "SKIPPED bin/checks_libs/cmp_check_*: code/checks_libs/gcc13_introsort_copy.h is not distributed (README.md)"
fi
if [ -f code/checks_libs/gcc13_introsort_copy.h ] && [ -f code/checks_libs/msvc_sort_copy.h ]; then
  b g++ -O2 -std=c++17          -o bin/checks_libs/depth               code/checks_libs/depth.cpp
else
  echo "SKIPPED bin/checks_libs/depth: gcc13_introsort_copy.h and msvc_sort_copy.h are not distributed (README.md)"
fi
echo "build.sh: $n programs built, no errors"
