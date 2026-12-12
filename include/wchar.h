/* Extended multibyte and wide character utilities (C99 §7.24).
   wchar_t is the port's @WCHAR_TYPE@, and its width, read from WCHAR_MAX, decides the characters. Of
   16 bits it holds one character of the Basic Multilingual Plane, U+0000 to U+FFFF, the surrogates
   D800-DFFF aside, and the "C" locale's multibyte encoding is UTF-8 of one to three bytes; wider
   (WCHAR_MAX above 0xFFFF) it holds any character, U+0000 to U+10FFFF but the surrogates, and the
   encoding is UTF-8 of one to four bytes. That length is MB_CUR_MAX and MB_LEN_MAX. wint_t is
   unsigned int, and WEOF 0xFFFF, a noncharacter at either width. The encoding
   has no shift states, so mbstate_t only holds a character mbrtowc has read part of. A
   wide-oriented stream reads and writes that encoding. The stream functions
   take stdio.h's FILE, which this header names as POSIX.1-2024 asks. Each function is its own
   member of the library. */
#ifndef _WCHAR_H
#define _WCHAR_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

#ifndef __YALIBC_WCHAR_T
#define __YALIBC_WCHAR_T
typedef @WCHAR_TYPE@ wchar_t;
#endif

#ifndef __YALIBC_WINT_T
#define __YALIBC_WINT_T
typedef unsigned int wint_t;
#endif

/* The bits of a character read so far and the continuation bytes it still needs, none in the initial
   state, which a zeroed mbstate_t describes. __wc is wide enough for the one wide character ungetwc
   keeps in a stream's. */
#ifndef __YALIBC_MBSTATE
#define __YALIBC_MBSTATE
struct __yalibc_mbstate {
#if @WCHAR_MAX@ > 0xFFFF
    @UINT32_TYPE@ __wc;
#else
    unsigned short __wc;
#endif
    unsigned char __need;
};
#endif
#ifndef __YALIBC_MBSTATE_T
#define __YALIBC_MBSTATE_T
typedef struct __yalibc_mbstate mbstate_t;
#endif

/* time.h's broken-down time, for wcsftime, and stdio.h's stream, whose name FILE POSIX.1-2024 has
   this header define: an incomplete type here, which stdio.h completes. */
struct tm;
struct __yalibc_file;
#ifndef __YALIBC_FILE
#define __YALIBC_FILE
typedef struct __yalibc_file FILE;
#endif

/* stdarg.h's va_list, which POSIX.1-2024 has this header define, and the same type under the name
   the prototypes use. */
#ifndef __YALIBC_VA_LIST_NAME
#define __YALIBC_VA_LIST_NAME
typedef @VA_LIST_TYPE@ va_list;
#endif
#ifndef __YALIBC_VA_LIST
#define __YALIBC_VA_LIST
typedef @VA_LIST_TYPE@ __yalibc_va_list;
#endif

#define NULL ((void *)0)

#define WCHAR_MIN @WCHAR_MIN@
#define WCHAR_MAX @WCHAR_MAX@
#ifndef WEOF
#define WEOF 0xFFFFu
#endif

int fwprintf(struct __yalibc_file *restrict stream, const wchar_t *restrict format, ...);
int fwscanf(struct __yalibc_file *restrict stream, const wchar_t *restrict format, ...);
int swprintf(wchar_t *restrict s, size_t n, const wchar_t *restrict format, ...);
int swscanf(const wchar_t *restrict s, const wchar_t *restrict format, ...);
int vfwprintf(struct __yalibc_file *restrict stream, const wchar_t *restrict format, __yalibc_va_list arg);
int vfwscanf(struct __yalibc_file *restrict stream, const wchar_t *restrict format, __yalibc_va_list arg);
int vswprintf(wchar_t *restrict s, size_t n, const wchar_t *restrict format, __yalibc_va_list arg);
int vswscanf(const wchar_t *restrict s, const wchar_t *restrict format, __yalibc_va_list arg);
int vwprintf(const wchar_t *restrict format, __yalibc_va_list arg);
int vwscanf(const wchar_t *restrict format, __yalibc_va_list arg);
int wprintf(const wchar_t *restrict format, ...);
int wscanf(const wchar_t *restrict format, ...);

wint_t fgetwc(struct __yalibc_file *stream);
wchar_t *fgetws(wchar_t *restrict s, int n, struct __yalibc_file *restrict stream);
wint_t fputwc(wchar_t c, struct __yalibc_file *stream);
int fputws(const wchar_t *restrict s, struct __yalibc_file *restrict stream);
int fwide(struct __yalibc_file *stream, int mode);
wint_t getwc(struct __yalibc_file *stream);
wint_t getwchar(void);
wint_t putwc(wchar_t c, struct __yalibc_file *stream);
wint_t putwchar(wchar_t c);
wint_t ungetwc(wint_t c, struct __yalibc_file *stream);

double wcstod(const wchar_t *restrict s, wchar_t **restrict end);
float wcstof(const wchar_t *restrict s, wchar_t **restrict end);
long double wcstold(const wchar_t *restrict s, wchar_t **restrict end);
long wcstol(const wchar_t *restrict s, wchar_t **restrict end, int base);
long long wcstoll(const wchar_t *restrict s, wchar_t **restrict end, int base);
unsigned long wcstoul(const wchar_t *restrict s, wchar_t **restrict end, int base);
unsigned long long wcstoull(const wchar_t *restrict s, wchar_t **restrict end, int base);

wchar_t *wcscpy(wchar_t *restrict s1, const wchar_t *restrict s2);
wchar_t *wcsncpy(wchar_t *restrict s1, const wchar_t *restrict s2, size_t n);
wchar_t *wmemcpy(wchar_t *restrict s1, const wchar_t *restrict s2, size_t n);
wchar_t *wmemmove(wchar_t *s1, const wchar_t *s2, size_t n);
wchar_t *wcscat(wchar_t *restrict s1, const wchar_t *restrict s2);
wchar_t *wcsncat(wchar_t *restrict s1, const wchar_t *restrict s2, size_t n);
int wcscmp(const wchar_t *s1, const wchar_t *s2);
int wcscoll(const wchar_t *s1, const wchar_t *s2);
int wcsncmp(const wchar_t *s1, const wchar_t *s2, size_t n);
size_t wcsxfrm(wchar_t *restrict s1, const wchar_t *restrict s2, size_t n);
int wmemcmp(const wchar_t *s1, const wchar_t *s2, size_t n);
wchar_t *wcschr(const wchar_t *s, wchar_t c);
size_t wcscspn(const wchar_t *s1, const wchar_t *s2);
wchar_t *wcspbrk(const wchar_t *s1, const wchar_t *s2);
wchar_t *wcsrchr(const wchar_t *s, wchar_t c);
size_t wcsspn(const wchar_t *s1, const wchar_t *s2);
wchar_t *wcsstr(const wchar_t *restrict s1, const wchar_t *restrict s2);
wchar_t *wcstok(wchar_t *restrict s1, const wchar_t *restrict s2, wchar_t **restrict ptr);
wchar_t *wmemchr(const wchar_t *s, wchar_t c, size_t n);
size_t wcslen(const wchar_t *s);
wchar_t *wmemset(wchar_t *s, wchar_t c, size_t n);

size_t wcsftime(wchar_t *restrict s, size_t maxsize, const wchar_t *restrict format, const struct tm *restrict timeptr);

wint_t btowc(int c);
int wctob(wint_t c);
int mbsinit(const mbstate_t *ps);
size_t mbrlen(const char *restrict s, size_t n, mbstate_t *restrict ps);
size_t mbrtowc(wchar_t *restrict pwc, const char *restrict s, size_t n, mbstate_t *restrict ps);
size_t wcrtomb(char *restrict s, wchar_t wc, mbstate_t *restrict ps);
size_t mbsrtowcs(wchar_t *restrict dst, const char **restrict src, size_t len, mbstate_t *restrict ps);
size_t wcsrtombs(char *restrict dst, const wchar_t **restrict src, size_t len, mbstate_t *restrict ps);

/* POSIX.1-2024's functions of a locale object (README.md § Locale objects): every locale object is
   the "C" locale, where wcscoll_l and wcsxfrm_l are wcscoll and wcsxfrm, and the comparisons ignoring
   case compare what towlower maps each character to. */
#ifndef __YALIBC_LOCALE_T
#define __YALIBC_LOCALE_T
typedef struct __yalibc_locale *locale_t;
#endif

int wcscasecmp_l(const wchar_t *ws1, const wchar_t *ws2, locale_t locale);
int wcsncasecmp_l(const wchar_t *ws1, const wchar_t *ws2, size_t n, locale_t locale);
int wcscoll_l(const wchar_t *ws1, const wchar_t *ws2, locale_t locale);
size_t wcsxfrm_l(wchar_t *restrict ws1, const wchar_t *restrict ws2, size_t n, locale_t locale);

/* POSIX.1-2024's additions that take no locale_t. */
struct __yalibc_file *open_wmemstream(wchar_t **bufp, size_t *sizep);
wchar_t *wcpcpy(wchar_t *restrict s1, const wchar_t *restrict s2);
wchar_t *wcpncpy(wchar_t *restrict s1, const wchar_t *restrict s2, size_t n);
wchar_t *wcsdup(const wchar_t *s);
size_t wcslcat(wchar_t *restrict dst, const wchar_t *restrict src, size_t dstsize);
size_t wcslcpy(wchar_t *restrict dst, const wchar_t *restrict src, size_t dstsize);
size_t wcsnlen(const wchar_t *s, size_t maxlen);
int wcscasecmp(const wchar_t *s1, const wchar_t *s2);
int wcsncasecmp(const wchar_t *s1, const wchar_t *s2, size_t n);
int wcwidth(wchar_t wc);
int wcswidth(const wchar_t *pwcs, size_t n);
size_t mbsnrtowcs(wchar_t *restrict dst, const char **restrict src, size_t nmc, size_t len, mbstate_t *restrict ps);
size_t wcsnrtombs(char *restrict dst, const wchar_t **restrict src, size_t nwc, size_t len, mbstate_t *restrict ps);

#endif
