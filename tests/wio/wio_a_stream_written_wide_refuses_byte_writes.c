// A stream written wide first refuses every byte operation writing to it as one read wide refuses
// reading — fputc, fputs, fwrite and fprintf fail, setting the error indicator and EBADF — and what it
// wrote wide stays as it was (C99 §7.19.2p4-5).
#include "test.h"
#include "files_prelude.h"
#include <wchar.h>
int main(void) {
    FILE *f = fopen("o", "w");
    pu(fputwc(L'€', f)); pd(fwide(f, 0)); errno = 0; pd(fputc('x', f)); pd(ferror(f) != 0); pd(errno == EBADF);
    clearerr(f); errno = 0; pd(fputs("yz", f)); pd(errno == EBADF); pd((int)fwrite("y", 1, 1, f));
    pd(fprintf(f, "%d", 5) < 0); pd(fputws(L"é", f) >= 0); pd(fclose(f)); nl();
    return 0;
}
