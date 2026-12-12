/* Character classes in the "C" locale, which is ASCII (C99 §7.4, docs/libc.md). An argument is EOF
   or the value of an unsigned char; every byte from 128 up is in no class. Each function is its
   own member of libc.b8a. */
#ifndef _CTYPE_H
#define _CTYPE_H

int isalpha(int c);
int isdigit(int c);
int isalnum(int c);
int isspace(int c);
int isupper(int c);
int islower(int c);
int isxdigit(int c);
int ispunct(int c);
int isblank(int c);
int iscntrl(int c);
int isgraph(int c);
int isprint(int c);
int toupper(int c);
int tolower(int c);

/* POSIX.1-2024's functions of a locale object (docs/libc.md § Locale objects): every locale object is
   the "C" locale, so each answers as the function above it is named for. */
#ifndef __YALIBC_LOCALE_T
#define __YALIBC_LOCALE_T
typedef struct __yalibc_locale *locale_t;
#endif

int isalnum_l(int c, locale_t locale);
int isalpha_l(int c, locale_t locale);
int isblank_l(int c, locale_t locale);
int iscntrl_l(int c, locale_t locale);
int isdigit_l(int c, locale_t locale);
int isgraph_l(int c, locale_t locale);
int islower_l(int c, locale_t locale);
int isprint_l(int c, locale_t locale);
int ispunct_l(int c, locale_t locale);
int isspace_l(int c, locale_t locale);
int isupper_l(int c, locale_t locale);
int isxdigit_l(int c, locale_t locale);
int tolower_l(int c, locale_t locale);
int toupper_l(int c, locale_t locale);

#endif
