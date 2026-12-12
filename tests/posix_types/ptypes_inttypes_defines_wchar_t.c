// inttypes.h, first and alone, defines wchar_t (POSIX.1-2024 inttypes.h), the one type stddef.h and
// wchar.h define after it; strtoimax, strtoumax, wcstoimax and wcstoumax have their pages' types,
// every pointer parameter restrict.
#include <inttypes.h>
static wchar_t first[] = { '-', '4', '2', 'z', 0 };
static intmax_t (*f1)(const char *restrict, char **restrict, int) = strtoimax;
static uintmax_t (*f2)(const char *restrict, char **restrict, int) = strtoumax;
static intmax_t (*f3)(const wchar_t *restrict, wchar_t **restrict, int) = wcstoimax;
static uintmax_t (*f4)(const wchar_t *restrict, wchar_t **restrict, int) = wcstoumax;
#include <stddef.h>
#include <wchar.h>
#include <inttypes.h>
#include "test.h"
int main(void) {
    wchar_t *wend;
    char *end;
    const char *s = "-42z";
    pd((int)f1(s, &end, 10)); pd((int)(end - s));
    pd((int)f2(s + 1, &end, 10)); pd((int)(end - s));
    pd((int)f3(first, &wend, 10)); pd((int)(wend - first));
    pd((int)f4(first + 1, &wend, 10)); pd((int)(wend - first));
    pd(sizeof first[0] == sizeof(L'a'));
    putchar('.'); nl();
    return 0;
}
