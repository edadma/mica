/* POSIX.1-2024's monetary.h: strfmon, which formats monetary
   values as the C locale has them — no currency symbol, no grouping, '.' before the fraction and '-'
   before a negative value — and strfmon_l, which takes a locale object, always that locale's, and
   formats the same. */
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

#ifndef __YALIBC_LOCALE_T
#define __YALIBC_LOCALE_T
typedef struct __yalibc_locale *locale_t;
#endif

ssize_t strfmon(char *restrict s, size_t maxsize, const char *restrict format, ...);
ssize_t strfmon_l(char *restrict s, size_t maxsize, locale_t locale, const char *restrict format, ...);

#endif
