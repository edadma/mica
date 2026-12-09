// The table holds FOPEN_MAX streams, the three standard ones among them: with five files open the
// next `fopen` answers NULL with EMFILE and creates nothing, and a closed slot — stdin's too — is
// free again.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *f[5];
    const char *names[] = { "f0", "f1", "f2", "f3", "f4" };
    int i;
    pd(FOPEN_MAX);
    for (i = 0; i < 5; i++) { f[i] = fopen(names[i], "w"); pd(f[i] != NULL); }
    errno = 0; pd(fopen("never", "w") == NULL); pd(errno == EMFILE); nl();
    pd(fclose(f[2])); f[2] = fopen("x", "w"); pd(f[2] != NULL);
    errno = 0; pd(fopen("never", "w") == NULL); pd(errno == EMFILE);
    pd(fclose(stdin)); pd(fopen("y", "w") != NULL); nl();
    return 0;
}
