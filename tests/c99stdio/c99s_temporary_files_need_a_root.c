// With no root every open is EACCES, so neither function can tell a free name: both answer a null
// pointer with that error (`docs/libc.md` § Temporary files).
#include "test.h"
#include <errno.h>
int main(void) {
    char s[L_tmpnam];
    pd(L_tmpnam); pd(TMP_MAX); pd(tmpnam(s) == NULL); pd(errno == EACCES); pd(tmpfile() == NULL); pd(errno == EACCES); nl();
    return 0;
}
