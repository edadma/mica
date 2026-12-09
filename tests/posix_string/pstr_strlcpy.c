// `strlcpy` copies at most dstsize - 1 bytes and a NUL, none at all for dstsize 0, and answers the
// length of src: a source that fits, one that exactly fits, one a byte over and one well over, the
// empty one, and sizes 0 and 1 (POSIX.1-2024 strlcpy).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char b[6];
    memset(b, 'x', 6); pd(strlcpy(b, "abc", 6)); pm(b, 6);
    memset(b, 'x', 6); pd(strlcpy(b, "abcde", 6)); pm(b, 6);
    memset(b, 'x', 6); pd(strlcpy(b, "abcdef", 6)); pm(b, 6);
    memset(b, 'x', 6); pd(strlcpy(b, "abcdefgh", 6)); pm(b, 6);
    memset(b, 'x', 6); pd(strlcpy(b, "", 6)); pm(b, 2);
    memset(b, 'x', 6); pd(strlcpy(b, "abc", 0)); pm(b, 1);
    memset(b, 'x', 6); pd(strlcpy(b, "abc", 1)); pm(b, 2);
    return 0;
}
