/* The common definitions (C99 §7.17). size_t and ptrdiff_t are
   the unsigned and signed integer types a pointer wide, @SIZE_TYPE@ and @PTRDIFF_TYPE@ beside this
   build's @INT_BITS@-bit int, and wchar_t the wide character's type, @WCHAR_TYPE@, each written in
   from the port's values. */
#ifndef _STDDEF_H
#define _STDDEF_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

typedef @PTRDIFF_TYPE@ ptrdiff_t;

#ifndef __YALIBC_WCHAR_T
#define __YALIBC_WCHAR_T
typedef @WCHAR_TYPE@ wchar_t;
#endif

#define NULL ((void *)0)

#define offsetof(type, member) __builtin_offsetof(type, member)

/* C11's type of the greatest fundamental alignment (§7.19p2), for a program read as C11 or later:
   every alignment the target has is 1 (docs/abi.md), so any object type would do, and the widest
   is taken. */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
typedef long double max_align_t;
#endif

#endif
