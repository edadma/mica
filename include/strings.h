/* POSIX.1-2024's strings.h (docs/libc.md § POSIX strings): the first set bit, and comparison ignoring
   case in the POSIX locale, which is the "C" locale's ASCII. Each function is its own member of
   libc.b8a. strcasecmp_l and strncasecmp_l take a locale object, which is always that locale
   (docs/libc.md § Locale objects). */
#ifndef _STRINGS_H
#define _STRINGS_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

int ffs(int i);
int ffsl(long i);
int ffsll(long long i);
int strcasecmp(const char *s1, const char *s2);
int strncasecmp(const char *s1, const char *s2, size_t n);

#ifndef __YALIBC_LOCALE_T
#define __YALIBC_LOCALE_T
typedef struct __yalibc_locale *locale_t;
#endif

int strcasecmp_l(const char *s1, const char *s2, locale_t locale);
int strncasecmp_l(const char *s1, const char *s2, size_t n, locale_t locale);

#endif
