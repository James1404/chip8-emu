cmake_minimum_required(VERSION 3.27.7)

project(chip8 VERSION 0.01)

set(CMAKE_EXPORT_COMPILE_COMMANDS True)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED True)
set(CMAKE_C_EXTENSIONS OFF)

set(chip8_CURRENT_DIR ${CMAKE_CURRENT_SOURCE_DIR})



if (MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -pedantic -Werror)
endif()

find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3-shared)
find_package(SDL3_image REQUIRED CONFIG REQUIRED COMPONENTS SDL3_image-shared)

# add_definitions(-DEXE_NAME)

add_executable(chip8)

target_link_libraries(chip8 PUBLIC
  SDL3::SDL3
  SDL3_image::SDL3_image
)

target_include_directories(chip8 PUBLIC
  ${chip8_CURRENT_DIR}/include
  # PRIVATE
  # ${chip8_CURRENT_DIR}/deps/stb
)

file(GLOB chip8_src
	${chip8_CURRENT_DIR}/src/*.c
)

target_sources(chip8 PRIVATE
  ${chip8_src}
)
