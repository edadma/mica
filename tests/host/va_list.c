/* The three headers that define va_list, in the order ORDER_<n> names, and a use of each macro and
   of a v-function with it: tests/run.sysl checks that this compiles for targets whose va_list is a
   pointer, a structure and an array, so that the headers' type is the one the compiler's macros
   take wherever the port's value names it. */
#if defined ORDER_1
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#elif defined ORDER_2
#include <stdarg.h>
#include <wchar.h>
#include <stdio.h>
#elif defined ORDER_3
#include <stdio.h>
#include <stdarg.h>
#include <wchar.h>
#elif defined ORDER_4
#include <stdio.h>
#include <wchar.h>
#include <stdarg.h>
#elif defined ORDER_5
#include <wchar.h>
#include <stdarg.h>
#include <stdio.h>
#else
#include <wchar.h>
#include <stdio.h>
#include <stdarg.h>
#endif

int say(const wchar_t *wide, const char *format, ...)
{
    va_list ap;
    va_list again;
    int n;

    va_start(ap, format);
    va_copy(again, ap);
    n = vprintf(format, ap);
    n += vwprintf(wide, again);
    n += va_arg(again, int);
    va_end(again);
    va_end(ap);
    return n;
}

/* A va_list parameter, which is a pointer where va_list is an array. */
int pass(const char *format, va_list ap)
{
    va_list copy;
    int n;

    va_copy(copy, ap);
    n = vprintf(format, copy);
    va_end(copy);
    return n + vprintf(format, ap);
}
