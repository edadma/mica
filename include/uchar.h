/* Unicode utilities (C11 §7.28). char16_t is uint_least16_t and
   char32_t uint_least32_t (§7.28p2), written here as stdint.h writes those two, so that this header
   declares no name of stdint.h's. A char16_t string is UTF-16 and a char32_t one UTF-32. The "C"
   locale's multibyte encoding is wchar.h's, and these functions convert to and from exactly its
   characters. Where wchar_t is wider than 16 bits (WCHAR_MAX above 0xFFFF) that is UTF-8 of one to
   four bytes, every character U+0000 to U+10FFFF but the surrogates: one past U+FFFF is two char16_t,
   a surrogate pair, the second of which mbrtoc16 gives with the answer (size_t)-3 and c16rtomb
   completes into four bytes. Where wchar_t is of 16 bits it is UTF-8 of one to three bytes, U+0000 to
   U+FFFF but the surrogates, so a character mbrtoc16 reads is always one char16_t and (size_t)-3 is
   never its answer, and a char32_t past U+FFFF, or a surrogate pair given to c16rtomb, has no
   multibyte character: an encoding error. mbstate_t is wchar.h's. Each function is its own member of
   the library. */
#ifndef _UCHAR_H
#define _UCHAR_H

#include <@CONFIG_HEADER@>

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

/* wchar.h's conversion state: the bits of a character read so far and the continuation bytes it
   still needs, none in the initial state, which a zeroed mbstate_t describes; c16rtomb marks in it a
   high surrogate waiting for its partner and mbrtoc16 a low one waiting to be given. __wc is wide
   enough for the one wide character ungetwc keeps in a stream's. */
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

typedef @UINT16_TYPE@ char16_t;
typedef @UINT32_TYPE@ char32_t;

size_t mbrtoc16(char16_t *restrict pc16, const char *restrict s, size_t n, mbstate_t *restrict ps);
size_t c16rtomb(char *restrict s, char16_t c16, mbstate_t *restrict ps);
size_t mbrtoc32(char32_t *restrict pc32, const char *restrict s, size_t n, mbstate_t *restrict ps);
size_t c32rtomb(char *restrict s, char32_t c32, mbstate_t *restrict ps);

#endif
