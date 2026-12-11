/* __yalibc_wide_hook: the address of __yalibc_format_wide, the writer of %lc, %ls and the wprintf family's
   c and s conversions, for __format to call through (docs/libc.md § Formatted output). This is the
   portable definition, an ordinary reference, so a program that links __format links the writer too.
   A port whose linker has weak imports supplies its own member of this name holding a weak reference
   instead, which leaves the writer out of a program that converts no wide character
   (docs/libc.md § Porting); Bitty8's is __yalibc_wide_hook.s. */
#include "__stdio.h"

__yalibc_conv *const __yalibc_wide_hook = __yalibc_format_wide;
