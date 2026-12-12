/* What iconv.h's members share: a conversion descriptor is the number __YALIBC_ICONV_CD + 16 * the
   codeset converted from + the codeset converted to, cast to iconv_t — never a null pointer and
   never (iconv_t)-1 — and the codesets are numbered as below. */
#ifndef __YALIBC_ICONV_H
#define __YALIBC_ICONV_H

#define __YALIBC_ICONV_UTF8 0u
#define __YALIBC_ICONV_ASCII 1u
#define __YALIBC_ICONV_LATIN1 2u
#define __YALIBC_ICONV_UTF16BE 3u
#define __YALIBC_ICONV_UTF16LE 4u
#define __YALIBC_ICONV_UTF32BE 5u
#define __YALIBC_ICONV_UTF32LE 6u

#define __YALIBC_ICONV_CD 0x100u

/* Whether the unsigned long v is a descriptor iconv_open answers. */
#define __YALIBC_ICONV_VALID(v) (((v) & ~0x77ul) == __YALIBC_ICONV_CD && ((v) >> 4 & 7u) < 7u && ((v) & 7u) < 7u)

#endif
