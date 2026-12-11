/* __yalibc_scan_wide_hook: the address of __yalibc_scan_wide, which stores what a %lc, %ls or %l[ of the
   scanf family, or a c, s or [ of the wscanf family, converts between the narrow and the wide, for
   __yalibc_scan to call through (docs/libc.md § Formatted input). This is the portable definition, an
   ordinary reference, so a program that links __yalibc_scan links the conversions too. A port whose
   linker has weak imports supplies its own member of this name holding a weak reference instead,
   which leaves them out of a program that converts no wide character (docs/libc.md § Porting);
   Bitty8's is __yalibc_scan_wide_hook.s. */
#include "__stdio.h"

__yalibc_scan_conv *const __yalibc_scan_wide_hook = __yalibc_scan_wide;
