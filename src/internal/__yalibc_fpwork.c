/* __yalibc_fpwork: the work area of the decimal conversions — __yalibc_format_float's digits, __yalibc_strtod's big
   integers — in the program's .bss only when one of them is linked (docs/libc.md § Floating
   conversions). */
#include "__fp.h"

unsigned char __yalibc_fpwork[__YALIBC_FPWORK];
