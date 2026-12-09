// `stpcpy` answers the NUL it wrote; `stpncpy` writes exactly n bytes, NULs after a short source, and
// answers the first NUL it wrote or dst + n when it wrote none: a source that exactly fits, one longer
// and one a byte short, and n of 0, which writes nothing (POSIX.1-2024 stpcpy, stpncpy).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char b[8], *e;
    e = stpcpy(b, "abc"); pd((int16_t)(e - b)); pd(*e); ps(b); e = stpcpy(b, ""); pd((int16_t)(e - b)); pd(b[0]); nl();
    memset(b, 'x', 8); e = stpncpy(b, "ab", 5); pd((int16_t)(e - b)); pm(b, 6);
    memset(b, 'x', 8); e = stpncpy(b, "abcde", 5); pd((int16_t)(e - b)); pm(b, 6);
    memset(b, 'x', 8); e = stpncpy(b, "abcdefg", 5); pd((int16_t)(e - b)); pm(b, 6);
    memset(b, 'x', 8); e = stpncpy(b, "abcd", 5); pd((int16_t)(e - b)); pm(b, 6);
    memset(b, 'x', 8); e = stpncpy(b, "", 3); pd((int16_t)(e - b)); pm(b, 4);
    memset(b, 'x', 8); e = stpncpy(b, "abc", 0); pd((int16_t)(e - b)); pm(b, 1);
    return 0;
}
