// The table's slots: memory streams take them as fopen does, EMFILE when all are taken, and a slot
// closed is open again (POSIX.1-2024 fmemopen).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char b[4];
    FILE *f[FOPEN_MAX];
    int i;
    for (i = 3; i < FOPEN_MAX; i++) f[i] = fmemopen(b, 4, "w");
    errno = 0; pd(fmemopen(b, 4, "w") == NULL); pd(errno == EMFILE); errno = 0; pd(fopen("x", "r") == NULL); pd(errno == EMFILE);
    fclose(f[4]); f[4] = fmemopen(b, 4, "r"); pd(f[4] != NULL); nl();
    return 0;
}
