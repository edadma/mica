// When the heap has no room for a buffer `fopen` still opens the file, unbuffered: each byte reaches
// the file as it is put.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *f, *g;
    int c;
    while (malloc(256)) ;
    while (malloc(1)) ;
    f = fopen("f", "w"); pd(f != NULL);
    fputs("abc", f);
    g = fopen("f", "r");
    while ((c = fgetc(g)) != EOF) pd(c);
    nl();
    return 0;
}
