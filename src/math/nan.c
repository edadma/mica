/* nan: a quiet NaN, the canonical one whatever tag says (C99 §7.12.11.2: the tag's meaning is the
   implementation's; docs/libc.md § math.h). */
#include <math.h>
#include "__fp.h"

double nan(const char *tag)
{
    union __yalibc_dbits v;

    (void)tag;
    v.u = __YALIBC_DNAN;
    return v.d;
}
