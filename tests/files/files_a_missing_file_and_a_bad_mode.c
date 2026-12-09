// A missing file: `r` and `r+` answer NULL with ENOENT, as does `w` in a missing directory, while
// `w` and `a+` create it; a mode not starting with r, w or a is EINVAL.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *f;
    errno = 0; pd(fopen("missing", "r") == NULL); pd(errno == ENOENT);
    errno = 0; pd(fopen("missing", "r+") == NULL); pd(errno == ENOENT);
    errno = 0; pd(fopen("nodir/x", "w") == NULL); pd(errno == ENOENT); nl();
    f = fopen("made", "w"); pd(f != NULL); pd(fclose(f));
    f = fopen("appended", "a+"); pd(f != NULL); pd(fclose(f)); nl();
    errno = 0; pd(fopen("made", "x") == NULL); pd(errno == EINVAL);
    errno = 0; pd(fopen("made", "") == NULL); pd(errno == EINVAL); nl();
    return 0;
}
