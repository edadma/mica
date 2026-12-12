// A wide memory stream grows as it is written, 300 characters of three bytes each counted as 300, and
// a byte memory stream open beside it keeps counting bytes; a move far past the end and one write
// there leave null wide characters between and one after; both close with their last sizes; and a
// stream opened in the slot a closed one left starts empty (POSIX.1-2024 open_wmemstream).
#include "test.h"
#include "posix_prelude.h"
#include <wchar.h>
static void end(void) { ps("|"); nl(); }
int main(void) {
    char *bp;
    wchar_t *p;
    size_t bz, z;
    int i, ok = 1;
    FILE *b = open_memstream(&bp, &bz);
    FILE *f = open_wmemstream(&p, &z);
    for (i = 0; i < 300; i++) fputwc((wchar_t)(0x4E00 + i), f);
    fputs("abc", b); fflush(f); fflush(b);
    for (i = 0; i < 300; i++) if (p[i] != (wchar_t)(0x4E00 + i)) ok = 0;
    pd(z); pd(bz); pd(ok); pd(p[300] == 0); end();
    pd(fseek(f, 700, SEEK_CUR)); fputwc(L'Z', f); fflush(f);
    for (ok = 1, i = 300; i < 1000; i++) if (p[i] != 0) ok = 0;
    pd(z); pd(ok); pd(p[1000] == L'Z'); pd(p[1001] == 0); end();
    pd(fclose(f)); pd(fclose(b)); pd(z); pd(bz); ps(bp); end(); free(p); free(bp);
    f = open_wmemstream(&p, &z); pd(z); pd(p[0] == 0); pd(fputws(L"ok", f) >= 0); pd(fclose(f)); pd(z);
    pu((uint16_t)p[0]); pu((uint16_t)p[1]); pu((uint16_t)p[2]); end(); free(p);
    return 0;
}
