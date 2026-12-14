#ifndef __UTILS_TYPES_H__
#define __UTILS_TYPES_H__

// Internal types of HTModLoader.

#include <stdint.h>
#include <string>

using i08 = int8_t;
using u08 = uint8_t;
using i16 = int16_t;
using u16 = uint16_t;
using i32 = int32_t;
using u32 = uint32_t;
using i64 = uint64_t;
using u64 = uint64_t;

using f32 = float;
using f64 = double;

using cstring = const char *;
using cwstring = const wchar_t *;

using htstr = std::string;
using htwcs = std::wstring;

#endif
