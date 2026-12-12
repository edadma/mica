// stdio.h declares each of these with the type its page gives, restrict where the page has it
// (POSIX.1-2024 stdio.h); fclose's parameter has none.
#include <stdio.h>
#include <stdarg.h>
#include "test.h"
#define P(decl, name) { decl = name; n += f != 0; }
int main(void) {
    int n = 0;
    P(int (*f)(FILE *), fclose)
    P(int (*f)(FILE *restrict, fpos_t *restrict), fgetpos)
    P(char *(*f)(char *restrict, int, FILE *restrict), fgets)
    P(FILE *(*f)(const char *restrict, const char *restrict), fopen)
    P(int (*f)(FILE *restrict, const char *restrict, ...), fprintf)
    P(int (*f)(const char *restrict, FILE *restrict), fputs)
    P(size_t (*f)(void *restrict, size_t, size_t, FILE *restrict), fread)
    P(FILE *(*f)(const char *restrict, const char *restrict, FILE *restrict), freopen)
    P(int (*f)(FILE *restrict, const char *restrict, ...), fscanf)
    P(size_t (*f)(const void *restrict, size_t, size_t, FILE *restrict), fwrite)
    P(int (*f)(const char *restrict, ...), printf)
    P(int (*f)(const char *restrict, ...), scanf)
    P(void (*f)(FILE *restrict, char *restrict), setbuf)
    P(int (*f)(FILE *restrict, char *restrict, int, size_t), setvbuf)
    P(int (*f)(char *restrict, size_t, const char *restrict, ...), snprintf)
    P(int (*f)(char *restrict, const char *restrict, ...), sprintf)
    P(int (*f)(const char *restrict, const char *restrict, ...), sscanf)
    P(int (*f)(FILE *restrict, const char *restrict, va_list), vfprintf)
    P(int (*f)(FILE *restrict, const char *restrict, va_list), vfscanf)
    P(int (*f)(const char *restrict, va_list), vprintf)
    P(int (*f)(const char *restrict, va_list), vscanf)
    P(int (*f)(char *restrict, size_t, const char *restrict, va_list), vsnprintf)
    P(int (*f)(char *restrict, const char *restrict, va_list), vsprintf)
    P(int (*f)(const char *restrict, const char *restrict, va_list), vsscanf)
    pd(n); putchar('.'); nl();
    return 0;
}
