/*
 * SPDX-License-Identifier: MIT
 *
 * Copyright (c) 2003 Thomas Combeleran
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 *
 */

#ifndef SCUMMTR_COMMON_TYPES_HPP
#define SCUMMTR_COMMON_TYPES_HPP

#if defined(__MSDOS__) && !defined(__DJGPP__)
#  error "Building for DOS is currently only supported with DJGPP"
#endif

#if defined(_MSC_VER) && _MSC_VER < 1900
#  error "Visual Studio 2015 or better is required"
#endif

#ifndef SCUMMTR_BUILD_DATE
#define SCUMMTR_BUILD_DATE "UNDEFINED-UNKNOWN"
#endif

#include <climits>

#if CHAR_BIT != 8 || UCHAR_MAX != 0xff || USHRT_MAX != 0xffff || UINT_MAX != 0xffffffffU
#  error "The types provided by your compiler are not supported"
#endif

#if (-1 & 3) != 3
#  error "Building for CPUs not using two's complement is not supported"
#endif

// No EBCDIC, thanks (some value checks taken from Perl)
#if !('A' == 65 && 'a' == 97 && '0' == 48 && 'M' == 0x4d && 'J'-'I' == 1 && 'S'-'R' == 1)
#  error "Building with a non-ASCII-compatible character set is not supported"
#endif

#ifdef _MSC_VER
typedef unsigned __int8 byte;
typedef unsigned __int8 uint8;
typedef unsigned __int16 uint16;
typedef unsigned __int32 uint32;
typedef __int8 int8;
typedef __int16 int16;
typedef __int32 int32;
#else
// note: will do for almost any current 32-bit or 64-bit arch.
typedef unsigned char byte;
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned int uint32;
typedef signed char int8;
typedef short int16;
typedef int int32;
#endif

#if !defined(__GNUC__) && !defined(__clang__)
#  define  __attribute__(x)  /* NOTHING */
#endif

#ifndef __has_feature
#  define __has_feature(x)      0
#endif

#ifdef __GNUC__
#  define GCC_MIN(major, minor) (__GNUC__ > (major) || (__GNUC__ == (major) && __GNUC_MINOR__ >= (minor)))
#else
#  define GCC_MIN(major, minor) 0
#endif

#if defined(__clang__) || GCC_MIN(4,6)
#  define SCUMMTR_HAS_GOOD_GCC_DIAGNOSTIC_PRAGMA_FEATURES	1
#endif

#ifdef _MSC_VER
#  define SCUMMTR_NORETURN_PREFIX  __declspec(noreturn)
#else
#  define SCUMMTR_NORETURN_PREFIX
#  define _Printf_format_string_
#endif

// clang-format off
#define MKTAG2(a,b)     ((uint16)((b) | ((a) << 8)))
#define MKTAG4(a,b,c,d) ((uint32)((d) | ((c) << 8) | ((b) << 16) | ((a) << 24)))
// clang-format on

#if __cplusplus < 201103L && !defined(_MSC_VER)
#  if !defined(nullptr) && !defined(_NATIVE_NULLPTR_SUPPORTED) && !__has_feature(cxx_nullptr) && !(GCC_MIN(4,6) && defined(__GXX_EXPERIMENTAL_CXX0X__) && __GXX_EXPERIMENTAL_CXX0X__)
#    define nullptr       0
#  endif
#  define override
#endif

// note: assuming that your compiler optimizes this to a constant expression
static inline bool cpu_is_little_endian()
{
	union
	{
		byte c[4];
		uint32 i;
	} u;

	u.i = 0x12345678;

	return u.c[0] == 0x78;
}

#endif
