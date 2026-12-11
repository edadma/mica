/* nanf: the canonical quiet float NaN, whatever tag says (C99 §7.12.11.2). */
#include <math.h>
#include "__fp.h"

float nanf(const char *tag)
{
    union __yalibc_fbits v;

    (void)tag;
    v.u = __YALIBC_FNAN;
    return v.f;
}
