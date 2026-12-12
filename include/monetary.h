/* POSIX.1-2024's monetary.h (docs/libc.md § Text and messages): strfmon, which formats monetary
   values as the C locale has them — no currency symbol, no grouping, '.' before the fraction and '-'
   before a negative value. */
#ifndef _MONETARY_H
#define _MONETARY_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

#ifndef __YALIBC_SSIZE_T
#define __YALIBC_SSIZE_T
typedef @PTRDIFF_TYPE@ ssize_t;
#endif

ssize_t strfmon(char *restrict s, size_t maxsize, const char *restrict format, ...);

#endif
