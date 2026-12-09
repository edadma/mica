// `strlcat` appends at most dstsize - strlen(dst) - 1 bytes and a NUL where it fits and answers
// strnlen(dst, dstsize) + strlen(src): an append that fits, exactly fits and is a byte over, an empty
// src, a dst with no NUL within dstsize — left as it is, its length taken as dstsize — and dstsize equal
// to dst's length, one more, and 0 (POSIX.1-2024 strlcat).
#include "test.h"
#include "posix_prelude.h"
static char b[6];
static void ab(void) { memset(b, 'x', 6); b[0] = 'a'; b[1] = 'b'; b[2] = 0; }
int main(void) {
    ab(); pd(strlcat(b, "cd", 6)); pm(b, 6);
    ab(); pd(strlcat(b, "cde", 6)); pm(b, 6);
    ab(); pd(strlcat(b, "cdef", 6)); pm(b, 6);
    ab(); pd(strlcat(b, "", 6)); pm(b, 4);
    memset(b, 'x', 6); pd(strlcat(b, "cd", 6)); pm(b, 6);
    ab(); pd(strlcat(b, "cd", 2)); pm(b, 4);
    ab(); pd(strlcat(b, "cd", 3)); pm(b, 4);
    ab(); pd(strlcat(b, "cd", 0)); pm(b, 4);
    return 0;
}
