// When a slot before the stream's is free, `fopen` opens the file there and `freopen` moves it into
// the stream's own, an unbuffered stream's one-byte buffer with it, leaving the other slot free.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *a = fopen("a", "r"), *b;
    while (malloc(64))
        ;
    b = fopen("b", "r");
    pd(b->buf == &b->one); fclose(a);
    while (malloc(64))
        ;
    pd(freopen("in", "r", b) == b); pd(b->buf == &b->one); pd(fgetc(b)); pd(fgetc(b)); pd(fopen("a", "r") == a); pd(fgetc(b)); nl();
    return 0;
}
