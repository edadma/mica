/* POSIX.1-2024's iconv.h (docs/libc.md § Text and messages): conversion between the codesets yalibc
   knows — UTF-8, ASCII, ISO-8859-1, UTF-16BE, UTF-16LE, UTF-32BE and UTF-32LE. None has a shift
   state, so a conversion descriptor is the pair of codesets and takes no memory. Each function is its
   own member of libc.b8a. */
#ifndef _ICONV_H
#define _ICONV_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

typedef void *iconv_t;

iconv_t iconv_open(const char *tocode, const char *fromcode);
size_t iconv(iconv_t cd, char **restrict inbuf, size_t *restrict inbytesleft, char **restrict outbuf,
             size_t *restrict outbytesleft);
int iconv_close(iconv_t cd);

#endif
