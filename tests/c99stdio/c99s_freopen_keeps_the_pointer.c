// `freopen` closes the stream and opens the file in its place, answering the same pointer: a file
// stream, stdin and stdout alike, the output written before it flushed. A null path is refused with
// EINVAL and the stream left as it was; a file that will not open leaves the stream closed.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    char s[16];
    FILE *a = fopen("a", "r");
    pd(freopen("b", "r", a) == a); pd(fgetc(a));
    pd(freopen("in", "r", stdin) == stdin); pd(scanf("%s", s)); ps(s); nl();
    pd(freopen(NULL, "r", a) == NULL); pd(errno == EINVAL); pd(fgetc(a));
    pd(freopen("missing", "r", a) == NULL); pd(errno == ENOENT); pd(fgetc(a)); nl();
    pd(freopen("out", "w", stdout) == stdout); printf("to the file\n");
    return 0;
}
