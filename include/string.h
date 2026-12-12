/* The string and memory functions (C99 §7.21, POSIX.1-2024's string.h, docs/libc.md). Each is its own
   member of libc.b8a. Characters are compared as unsigned char. */
#ifndef _STRING_H
#define _STRING_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

#define NULL ((void *)0)

void *memcpy(void *restrict dst, const void *restrict src, size_t n);
void *memmove(void *dst, const void *src, size_t n);
void *memset(void *dst, int c, size_t n);
int memcmp(const void *a, const void *b, size_t n);
size_t strlen(const char *s);
char *strcpy(char *restrict dst, const char *restrict src);
char *strncpy(char *restrict dst, const char *restrict src, size_t n);
char *strcat(char *restrict dst, const char *restrict src);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, size_t n);
char *strchr(const char *s, int c);
char *strrchr(const char *s, int c);
char *strstr(const char *haystack, const char *needle);
char *strerror(int errnum);
void *memchr(const void *s, int c, size_t n);
char *strncat(char *restrict dst, const char *restrict src, size_t n);
size_t strspn(const char *s, const char *accept);
size_t strcspn(const char *s, const char *reject);
char *strpbrk(const char *s, const char *accept);
char *strtok(char *restrict s, const char *restrict delim);
int strcoll(const char *a, const char *b);
size_t strxfrm(char *restrict dst, const char *restrict src, size_t n);

/* POSIX.1-2024's functions of string.h that need no system (docs/libc.md § POSIX strings). */
void *memccpy(void *restrict dst, const void *restrict src, int c, size_t n);
void *memmem(const void *haystack, size_t haystacklen, const void *needle, size_t needlelen);
char *stpcpy(char *restrict dst, const char *restrict src);
char *stpncpy(char *restrict dst, const char *restrict src, size_t n);
char *strdup(const char *s);
char *strndup(const char *s, size_t size);
int strerror_r(int errnum, char *strerrbuf, size_t buflen);
size_t strlcat(char *restrict dst, const char *restrict src, size_t dstsize);
size_t strlcpy(char *restrict dst, const char *restrict src, size_t dstsize);
size_t strnlen(const char *s, size_t maxlen);
char *strtok_r(char *restrict s, const char *restrict sep, char **restrict state);

/* POSIX.1-2024's functions of a locale object (docs/libc.md § Locale objects): every locale object is
   the "C" locale, so each is strcoll, strxfrm or strerror. */
#ifndef __YALIBC_LOCALE_T
#define __YALIBC_LOCALE_T
typedef struct __yalibc_locale *locale_t;
#endif

int strcoll_l(const char *a, const char *b, locale_t locale);
size_t strxfrm_l(char *restrict dst, const char *restrict src, size_t n, locale_t locale);
char *strerror_l(int errnum, locale_t locale);

#endif
