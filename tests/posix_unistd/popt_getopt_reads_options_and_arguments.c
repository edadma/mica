// Options apart and grouped; an argument attached and separate, the separate one beginning with '-'
// or empty; a group ending in the option that takes the argument; the end at an operand, at "--",
// optind counting it, at "-" alone and at a null element, optind left; a leading '+' in optstring,
// which changes nothing; and optind reset to 1 between runs, each starting from the first element
// (POSIX.1-2024 getopt).
#include "test.h"
#include "posix_prelude.h"
#include "getopt_prelude.h"
int main(void) {
    char *a[] = { "p", "-a", "-b", "x", NULL }, *b[] = { "p", "-ab", "-oval", "rest", NULL }, *c[] = { "p", "-o", "val", "-a", NULL };
    char *d[] = { "p", "-aoval", NULL }, *e[] = { "p", "-ao", "v", NULL }, *f[] = { "p", "-a", "--", "-b", NULL };
    char *g[] = { "p", "-a", "-", "-b", NULL }, *h[] = { "p", "-o", "-a", NULL }, *i[] = { "p", "-o", "", NULL }, *j[] = { "p", NULL };
    run(4, a, "abo:"); run(4, b, "abo:"); run(4, c, "abo:"); nl();
    run(2, d, "abo:"); run(3, e, "abo:"); run(4, f, "abo:"); run(4, g, "abo:"); nl();
    run(3, h, "abo:"); run(3, i, "abo:"); run(1, j, "abo:"); run(2, a, "+abo:"); run(2, j, "abo:"); nl();
    run(4, a, "abo:"); run(4, a, "abo:"); nl();
    return 0;
}
