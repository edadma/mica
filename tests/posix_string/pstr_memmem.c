// `memmem` finds the first occurrence of the needle's bytes, NULs among them, an empty needle at the
// start of any haystack, the empty one too; a needle ending exactly at the haystack's end is found and
// one a byte past it is not, nor one longer than the haystack (POSIX.1-2024 memmem).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    const char *h = "abcabcd", *z = "a\0b\0c";
    pp(memmem(h, 7, "abcd", 4), h); pp(memmem(h, 7, "abc", 3), h); pp(memmem(h, 7, "bca", 3), h);
    pp(memmem(h, 7, "", 0), h); pp(memmem(h, 0, "", 0), h); pp(memmem(h, 0, "a", 1), h);
    pp(memmem(h, 7, "cd", 2), h); pp(memmem(h, 6, "cd", 2), h); pp(memmem(h, 3, "abcd", 4), h);
    pp(memmem(h, 7, "abce", 4), h); pp(memmem(z, 5, "\0c", 2), z); pp(memmem(z, 5, "b\0", 2), z); pp(memmem(h, 7, "d", 1), h); nl();
    return 0;
}
