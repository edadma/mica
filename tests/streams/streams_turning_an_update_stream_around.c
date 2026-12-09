// A `+` stream turned from writing to reading flushes its output first, so no `fflush` is needed;
// turned from reading to writing before the end it drops its unread input and writes where its fd
// stands — past the bytes its buffer read ahead (C99 leaves both undefined).
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *f = fopen("f", "w+");
    pd(fputs("XY", f)); pd(fgetc(f)); pd(feof(f) != 0); fclose(f);
    f = fopen("g", "r+");
    pd(fgetc(f)); pd(fputs("Z", f)); pd(fgetc(f)); fclose(f); nl();
    return 0;
}
