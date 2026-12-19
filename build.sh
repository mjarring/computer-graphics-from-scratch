#!/bin/sh

set -eu

# Compile Definitions
cc_cflags="-std=c++17 -Wall -Wextra -Wpedantic -Werror -Wfloat-conversion -Wsign-conversion"
cc_cflags_debug="-g -O0 ${cc_cflags}"
cc_cflags_release="-O2 ${cc_cflags}"
cc_link="$(pkg-config --cflags --libs sdl3)"

# Create build directory
mkdir -p build

pushd build

# Compile
clang++ $cc_cflags_debug ../src/raytrace_main.cpp $cc_link -o raytrace
clang++ $cc_cflags_debug ../src/rasterizer_main.cpp $cc_link -o rasterizer

popd
