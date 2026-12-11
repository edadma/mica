/* strtof: the float that s spells (C99 §7.20.1.3), rounded once from the decimal itself — never
   through a double, which would round twice — by __yalibc_strtod (docs/libc.md § strtod). */
#include <stdlib.h>
#include "__fp.h"

unsigned long long __yalibc_strtod(const char *s, char **end, int single, int wide);

float strtof(const char *s, char **end)
{
    union __yalibc_fbits v;

    v.u = (unsigned long)__yalibc_strtod(s, end, 1, 0);
    return v.f;
}
