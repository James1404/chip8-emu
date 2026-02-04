build_dir := x"./build"

default: run

build:
    cmake -DCMAKE_BUILD_TYPE=Debug -S . -B {{build_dir}}
    cmake --build {{build_dir}}

run: build
    @{{build_dir}}/chip8

dbg: build
    @lldb {{build_dir}}/chip8

clean:
    @rm -rf {{build_dir}}
