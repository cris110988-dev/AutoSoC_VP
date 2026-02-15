// Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
//         _
//       c a d e n c e
//
// Author: Cristopher Villegas / ernesto@cadence.com
//
#pragma once

#include <stdlib.h>
#include <stdint.h>
#include <limits>
#include <time.h>
#include <string>
#include <ostream>
#include <set>
#include <queue>
#include <algorithm>
#include <systemc.h>
#include <functional>

#include <unordered_map>

#define VCML_ERROR     MWR_ERROR
#define VCML_ERROR_ON  MWR_ERROR_ON
#define VCML_REPORT    MWR_REPORT
#define VCML_REPORT_ON MWR_REPORT_ON

#define MWR_DECL_ALIGN(n)     __attribute__((aligned(n)))
#define VCML_KIND(name) \
    virtual const char* kind() const override { return "vcml::" #name; }

typedef unsigned int address_space;

enum vcml_address_space : address_space {
    VCML_AS_DEFAULT = 0,
};

enum : address_space {
    VCML_AS_TEST = VCML_AS_DEFAULT + 1,
};

typedef signed char i8;
typedef signed short i16;
typedef signed int i32;
typedef signed long long i64;

static_assert(sizeof(i8) == 1, "i8 invalid size");
static_assert(sizeof(i16) == 2, "i16 invalid size");
static_assert(sizeof(i32) == 4, "i32 invalid size");
static_assert(sizeof(i64) == 8, "i64 invalid size");

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

static_assert(sizeof(u8) == 1, "u8 invalid size");
static_assert(sizeof(u16) == 2, "u16 invalid size");
static_assert(sizeof(u32) == 4, "u32 invalid size");
static_assert(sizeof(u64) == 8, "u64 invalid size");

typedef float f32;
typedef double f64;

static_assert(sizeof(f32) == 4, "f32 invalid size");
static_assert(sizeof(f64) == 8, "f64 invalid size");

constexpr u64 bitmask(size_t width, size_t offset = 0) { return (offset >= 64) ? 0ull : ( (width >= 64) ? (~0ull << offset) : (((1ull << width) - 1) << offset) ); }

constexpr u64 bit(size_t offset) {
    return 1ull << offset;
}

enum vcml_access {
    VCML_ACCESS_NONE = 0x0,
    VCML_ACCESS_READ = 0x1,
    VCML_ACCESS_WRITE = 0x2,
    VCML_ACCESS_READ_WRITE = VCML_ACCESS_READ | VCML_ACCESS_WRITE
};

template <typename V, typename T>
inline bool stl_contains(const V& v, const T& t) {
    return std::find(v.begin(), v.end(), t) != v.end();
}
