#!/bin/sh

set -eu

# Compile Definitions
cc_cflags="-std=c99 -Wall -Wextra -Wpedantic -Werror"
cc_cflags_debug="-g -Og ${cc_cflags}"
cc_link="$(pkg-config --cflags --libs sdl3)"

# Create build directory
mkdir -p build

pushd build

# Compile
clang $cc_cflags_debug ../src/main.c $cc_link -o raytrace

popd
