/* What monetary.h's members share. */
#ifndef __YALIBC_MONETARY_H
#define __YALIBC_MONETARY_H

#include <monetary.h>
#include <stdarg.h>

/* strfmon with its values at ap, in the C locale, which is every locale's LC_MONETARY here. */
ssize_t __yalibc_vstrfmon(char *restrict s, size_t maxsize, const char *restrict format, va_list ap);

#endif
