/* __yalibc_wscan_hook: the address of __yalibc_wscan_float, the wscanf family's floating conversions, for
   __yalibc_wscan to call through (docs/libc.md § Formatted input). This is the portable definition, an
   ordinary reference, so a program that links __yalibc_wscan links the floating conversions too. A port
   whose linker has weak imports supplies its own member of this name holding a weak reference
   instead, which leaves them out of a program that reads no floating value (docs/libc.md § Porting);
   Bitty8's is __yalibc_wscan_hook.s. */
#include "__stdio.h"

int (*const __yalibc_wscan_hook)(struct __yalibc_wscan *, int, void *) = __yalibc_wscan_float;
