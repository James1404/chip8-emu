#pragma once

#include "spdlog/common.h"
#include "spdlog/spdlog.h"

#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

using i8  = int8_t;
using i16 = int16_t;
using i32 = int32_t;
using i64 = int64_t;

using byte  = char;
using ubyte = unsigned char;

using f32 = float;
using f64 = long double;

using isize = intptr_t;
using usize = uintptr_t;

constexpr u64 U8_MAX  = UCHAR_MAX;
constexpr u64 U16_MAX = USHRT_MAX;
constexpr u64 U32_MAX = ULONG_MAX;
constexpr u64 U64_MAX = ULLONG_MAX;

constexpr u64 I8_MAX  = CHAR_MAX;
constexpr u64 I16_MAX = SHRT_MAX;
constexpr u64 I32_MAX = LONG_MAX;
constexpr u64 I64_MAX = LLONG_MAX;

#define BIT_SET(v, bit) (v) |= (bit)
#define BIT_CLEAR(v, bit) (v) &= (bit)
#define BIT_TOGGLE(v, bit) (v) ^= (bit)
#define BIT_GET(v, bit) ((v >> bit) & 1)

#define ARRAY_LEN(x) (sizeof((x)) / sizeof((x)[0]))

#define UNUSED(...) ((void)(__VA_ARGS__))

template <typename... Args>
void LogInfo(spdlog::format_string_t<Args...> fmt, Args&&... args) {
    spdlog::info(fmt, std::forward<Args>(args)...);
}

template <typename... Args>
void LogWarn(spdlog::format_string_t<Args...> fmt, Args&&... args) {
    spdlog::warn(fmt, std::forward<Args>(args)...);
}

template <typename... Args>
void LogError(spdlog::format_string_t<Args...> fmt, Args&&... args) {
    spdlog::error(fmt, std::forward<Args>(args)...);
}
