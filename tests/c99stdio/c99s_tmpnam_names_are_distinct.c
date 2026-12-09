// `tmpnam` answers tmp000, tmp001, … in turn, passing over a name a file holds, into `s` or with a null
// `s` its own array; its TMP_MAX names are all different — each above the last — and the next call
// answers a null pointer. It makes no file (C99 §7.19.4.4).
#include "test.h"
#include "files_prelude.h"
int main(void) {
    char a[L_tmpnam], prev[L_tmpnam], *p;
    int i, ok = 1;
    p = tmpnam(a); pd(p == a); ps(a); nl();
    p = tmpnam(NULL); ps(p); pd(tmpnam(NULL) == p); ps(p); nl();
    strcpy(prev, p);
    for (i = 4; i < TMP_MAX; i++) {
        p = tmpnam(NULL);
        if (!p || strcmp(prev, p) >= 0)
            ok = 0;
        else
            strcpy(prev, p);
    }
    ps(prev); pd(ok); pd(tmpnam(a) == NULL); nl();
    return 0;
}
