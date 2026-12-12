/* POSIX.1-2024's langinfo.h (README.md § Locale objects): the items of language information
   nl_langinfo answers for the one locale, "C", which is the POSIX locale (XBD 7.3's definitions of it),
   its codeset UTF-8 (wchar.h). The items' numbers are in the order nl_langinfo reads them: the names
   of the days and months as time.h's members hold them, their abbreviations, the alternative month
   names (the same names), the strings of its own, and last the items whose string is empty. Each
   function is its own member of the library. */
#ifndef _LANGINFO_H
#define _LANGINFO_H

/* nl_types.h's type too, under the same guard. */
#ifndef __YALIBC_NL_ITEM
#define __YALIBC_NL_ITEM
typedef int nl_item;
#endif

#ifndef __YALIBC_LOCALE_T
#define __YALIBC_LOCALE_T
typedef struct __yalibc_locale *locale_t;
#endif

#define DAY_1 0
#define DAY_2 1
#define DAY_3 2
#define DAY_4 3
#define DAY_5 4
#define DAY_6 5
#define DAY_7 6
#define MON_1 7
#define MON_2 8
#define MON_3 9
#define MON_4 10
#define MON_5 11
#define MON_6 12
#define MON_7 13
#define MON_8 14
#define MON_9 15
#define MON_10 16
#define MON_11 17
#define MON_12 18
#define ABDAY_1 19
#define ABDAY_2 20
#define ABDAY_3 21
#define ABDAY_4 22
#define ABDAY_5 23
#define ABDAY_6 24
#define ABDAY_7 25
#define ABMON_1 26
#define ABMON_2 27
#define ABMON_3 28
#define ABMON_4 29
#define ABMON_5 30
#define ABMON_6 31
#define ABMON_7 32
#define ABMON_8 33
#define ABMON_9 34
#define ABMON_10 35
#define ABMON_11 36
#define ABMON_12 37
#define ALTMON_1 38
#define ALTMON_2 39
#define ALTMON_3 40
#define ALTMON_4 41
#define ALTMON_5 42
#define ALTMON_6 43
#define ALTMON_7 44
#define ALTMON_8 45
#define ALTMON_9 46
#define ALTMON_10 47
#define ALTMON_11 48
#define ALTMON_12 49
#define ABALTMON_1 50
#define ABALTMON_2 51
#define ABALTMON_3 52
#define ABALTMON_4 53
#define ABALTMON_5 54
#define ABALTMON_6 55
#define ABALTMON_7 56
#define ABALTMON_8 57
#define ABALTMON_9 58
#define ABALTMON_10 59
#define ABALTMON_11 60
#define ABALTMON_12 61
#define CODESET 62
#define D_T_FMT 63
#define D_FMT 64
#define T_FMT 65
#define T_FMT_AMPM 66
#define AM_STR 67
#define PM_STR 68
#define RADIXCHAR 69
#define YESEXPR 70
#define NOEXPR 71
#define ERA 72
#define ERA_D_FMT 73
#define ERA_D_T_FMT 74
#define ERA_T_FMT 75
#define ALT_DIGITS 76
#define THOUSEP 77
#define CRNCYSTR 78

char *nl_langinfo(nl_item item);
char *nl_langinfo_l(nl_item item, locale_t locale);

#endif
