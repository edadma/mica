/* wcstof: the float that the wide string s spells (C99 §7.24.4.1.1), rounded once from the decimal
   itself by __yalibc_strtod, as strtof reads a string (docs/libc.md § strtod). */
#include <wchar.h>
#include "__fp.h"

unsigned long long __yalibc_strtod(const char *s, char **end, int single, int wide);

float wcstof(const wchar_t *restrict s, wchar_t **restrict end)
{
    union __yalibc_fbits v;

    v.u = (unsigned long)__yalibc_strtod((const char *)s, (char **)end, 1, 1);
    return v.f;
}
