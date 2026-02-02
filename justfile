default: run

build:
    cmake -DCMAKE_BUILD_TYPE=Debug -S . -B build
    cmake --build build

run: build
    @./build/chip8

dbg: build
    @lldb ./build/chip8
