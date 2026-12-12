/* __yalibc_float_hook: the address of __yalibc_format_float, the formatter of the printf family's floating
   conversions, for __format to call through. This is the
   portable definition, an ordinary reference, so a program that links __format links the formatter
   too. A port whose linker has weak imports supplies its own member of this name holding a weak
   reference instead, which leaves the formatter out of a program that prints no floating value
   (README.md § Porting). */
#include "__stdio.h"

__yalibc_conv *const __yalibc_float_hook = __yalibc_format_float;
