/* __yalibc_scan_hook: the address of __yalibc_scan_float, the scanf family's floating conversions, for
   __yalibc_scan to call through (docs/libc.md § Formatted input). This is the portable definition, an
   ordinary reference, so a program that links __yalibc_scan links the floating conversions too. A port
   whose linker has weak imports supplies its own member of this name holding a weak reference
   instead, which leaves them out of a program that reads no floating value (docs/libc.md § Porting);
   Bitty8's is __yalibc_scan_hook.s. */
#include "__stdio.h"

int (*const __yalibc_scan_hook)(struct __yalibc_scan *, int, void *) = __yalibc_scan_float;
