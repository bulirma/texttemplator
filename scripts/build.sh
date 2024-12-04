#!/bin/sh

export CC=/usr/bin/clang
export CXX=/usr/bin/clang++
cmake --preset=dev-linux .
cp ./build/dev/compile_commands.json ./
ninja -C ./build/dev
