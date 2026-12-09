// `asprintf` and `vasprintf` write what sprintf would into memory from malloc of exactly its length and
// a NUL, answering the length: an empty output, a NUL among the bytes, a long field; with the heap taken
// they answer -1 and a null pointer with ENOMEM (POSIX.1-2024 asprintf).
#include "test.h"
#include "posix_prelude.h"
#include <stdarg.h>
static int va(char **s, const char *f, ...) { va_list ap; int r; va_start(ap, f); r = vasprintf(s, f, ap); va_end(ap); return r; }
int main(void) {
    char *s;
    pd(asprintf(&s, "%d-%s", 42, "ab")); ps(s); pd(strlen(s)); free(s);
    pd(asprintf(&s, "")); pd(s[0]); free(s);
    pd(asprintf(&s, "%c%c", 'x', 0)); pd(s[0]); pd(s[1]); pd(s[2]); free(s);
    pd(asprintf(&s, "%200d", 7)); pd(strlen(s)); pd(s[199]); free(s);
    pd(va(&s, "%s|%x", "va", 255)); ps(s); free(s); nl();
    exhaust();
    errno = 0; s = (char *)1; pd(asprintf(&s, "abc")); pd(s == NULL); pd(errno == ENOMEM); nl();
    return 0;
}
