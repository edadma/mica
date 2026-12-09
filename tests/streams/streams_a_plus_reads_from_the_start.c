// An `a+` stream reads from the start of the file until its first write, as its fd does; a host
// whose `fopen` moves to the end first (macOS's) reads nothing.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *f = fopen("f", "a+");
    pd(fgetc(f)); pd(fgetc(f)); pd(fputs("d", f)); pd(fgetc(f)); fclose(f); nl();
    return 0;
}
