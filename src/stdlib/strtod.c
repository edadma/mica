/* strtod: the double that s spells (C99 §7.20.1.3), read by __yalibc_strtod: rounded once, ties to even;
   ±HUGE_VAL and ERANGE past the largest double; ERANGE for a subnormal or zero result that is not
   exact (docs/libc.md § strtod). */
#include <stdlib.h>
#include "__fp.h"

unsigned long long __yalibc_strtod(const char *s, char **end, int single, int wide);

double strtod(const char *s, char **end)
{
    union __yalibc_dbits v;

    v.u = __yalibc_strtod(s, end, 0, 0);
    return v.d;
}
