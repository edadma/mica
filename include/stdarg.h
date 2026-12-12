/* Variable arguments (C99 §7.15). The macros are the compiler's builtins, and va_list is the
   type the port names for them: a pointer into the caller's argument area on one target, a
   structure or an array of one where arguments travel in registers. */
#ifndef _STDARG_H
#define _STDARG_H

/* wchar.h's too, under the same guard. */
#ifndef __YALIBC_VA_LIST_NAME
#define __YALIBC_VA_LIST_NAME
typedef @VA_LIST_TYPE@ va_list;
#endif

#define va_start(ap, last) __builtin_va_start(ap, last)
#define va_arg(ap, type) __builtin_va_arg(ap, type)
#define va_end(ap) __builtin_va_end(ap)
#define va_copy(dest, src) __builtin_va_copy(dest, src)

#endif
