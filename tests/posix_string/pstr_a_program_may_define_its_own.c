// A program may define a function of POSIX's that the headers declare: its own is the one it links, as
// every function is a member of its own.
#include "test.h"
#include "posix_prelude.h"
#include <strings.h>
char *strdup(const char *s) { (void)s; return "mine"; }
int ffs(int i) { return i + 100; }
ssize_t getline(char **line, size_t *n, FILE *f) { (void)line; (void)n; (void)f; return 77; }
int main(void) {
    ps(strdup("x")); pd(ffs(1)); pd((int16_t)getline(NULL, NULL, stdin)); pt(strndup("ab", 1)); nl();
    return 0;
}
