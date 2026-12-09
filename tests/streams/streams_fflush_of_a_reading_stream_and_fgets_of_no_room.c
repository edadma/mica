// `fflush` of a stream that is reading leaves its input in place (C99 leaves it undefined); `fgets`
// with n of 0 or less answers NULL.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    char s[4] = "abc";
    FILE *f = fopen("f", "r");
    pd(fgetc(f)); pd(fflush(f)); pd(fgetc(f));
    pd(fgets(s, 0, f) == NULL); pd(fgets(s, -1, f) == NULL); ps(s); pd(fgetc(f)); nl();
    return 0;
}
