// Write: w truncates with a NUL at the start; a write that moves the end of the contents writes a NUL
// after them while it fits, one inside them does not; a write past max_size is short, its error ENOSPC,
// and the memory holds what fitted — exactly fitting and one byte over (POSIX.1-2024 fmemopen).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char b[8];
    FILE *f;
    memset(b, 'x', 8); f = fmemopen(b, 8, "w"); pd(b[0]);
    pd(fputs("abc", f)); pm(b, 8);
    fseek(f, 1, SEEK_SET); fputc('Z', f); pm(b, 8); pd((int16_t)ftell(f));
    fseek(f, 0, SEEK_END); pd((int16_t)ftell(f)); pd(fputs("defgh", f) >= 0); pm(b, 8);
    errno = 0; pd(fputc('!', f)); pd(errno == ENOSPC); pd(ferror(f) != 0); pd(fclose(f)); nl();
    memset(b, 'x', 8); f = fmemopen(b, 8, "w"); fputs("abcde", f);
    errno = 0; pd(fputs("fgh!", f)); pd(errno == ENOSPC); pm(b, 8); fclose(f);
    memset(b, 'x', 8); f = fmemopen(b, 8, "w"); pd(fprintf(f, "%d|%s", 12, "x")); pm(b, 8); fclose(f);
    return 0;
}
