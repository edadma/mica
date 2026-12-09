// `fscanf` reads a file through its buffer and leaves the first character it did not take for the next
// read, `ftell` counting it as unread; `vfscanf`, `vscanf` and `vsscanf` take their arguments as a
// `va_list`; a stream that cannot read is an input failure.
#include "test.h"
#include "files_prelude.h"
#include <stdarg.h>
static int vs(const char *s, const char *fmt, ...) { va_list ap; int n; va_start(ap, fmt); n = vsscanf(s, fmt, ap); va_end(ap); return n; }
static int vf(FILE *f, const char *fmt, ...) { va_list ap; int n; va_start(ap, fmt); n = vfscanf(f, fmt, ap); va_end(ap); return n; }
static int v(const char *fmt, ...) { va_list ap; int n; va_start(ap, fmt); n = vscanf(fmt, ap); va_end(ap); return n; }
int main(void) {
    FILE *f = fopen("f", "r"), *g = fopen("g", "w");
    int a = 0, b = 0;
    char s[8];
    pd(fscanf(f, "%d%s", &a, s)); pd(a); ps(s); pd((int)ftell(f)); pd(fgetc(f)); pd(vf(f, "%d", &b)); pd(b); pd(fscanf(f, "%d", &b));
    pd(fgetc(f)); pd(fscanf(f, "%d", &b)); pd(b); pd(fscanf(f, "%d", &b)); pd(feof(f) != 0);
    pd(vs("4 5", "%d%d", &a, &b)); pd(a); pd(b); pd(v("%d", &a)); pd(a); pd(fscanf(g, "%d", &a)); pd(ferror(g) != 0); nl();
    return 0;
}
