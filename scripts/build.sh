#!/bin/sh

export CC=/usr/bin/clang
export CXX=/usr/bin/clang++
cmake --preset=dev-linux .
cp ./build/dev/compile_commands.json ./
ninja -C ./build/dev
for demofile in $( find ./build/dev/ -name "demo-*" -type f ); do
    cp $demofile ./demo/
done
