// stdlib.h declares getsubopt and the strto functions with the types their pages give, every
// pointer parameter restrict (POSIX.1-2024 stdlib.h), and they convert as before.
#include <stdlib.h>
#include "test.h"
#define P(decl, name) { decl = name; n += f != 0; }
int main(void) {
    int n = 0;
    char *end;
    const char *s = "12x";
    P(int (*f)(char **restrict, char *const *restrict, char **restrict), getsubopt)
    P(double (*f)(const char *restrict, char **restrict), strtod)
    P(float (*f)(const char *restrict, char **restrict), strtof)
    P(long (*f)(const char *restrict, char **restrict, int), strtol)
    P(long double (*f)(const char *restrict, char **restrict), strtold)
    P(long long (*f)(const char *restrict, char **restrict, int), strtoll)
    P(unsigned long (*f)(const char *restrict, char **restrict, int), strtoul)
    P(unsigned long long (*f)(const char *restrict, char **restrict, int), strtoull)
    pd(n);
    pd((int)strtol(s, &end, 10)); pd((int)(end - s));
    pd((int)strtoull(s, &end, 16)); pd((int)(end - s));
    pd(strtod(s, &end) == 12.0); pd((int)(end - s));
    putchar('.'); nl();
    return 0;
}
