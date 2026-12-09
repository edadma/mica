// An option not in optstring, and ':' as an option, answer '?'; a missing argument answers '?', or ':'
// when optstring begins with ':', optind then argc + 1; either way optopt is the option. Each error
// writes "<argv[0]>: illegal option -- c" or "<argv[0]>: option requires an argument -- c" on stderr,
// unless optstring begins with ':' (after a '+' too) or opterr is 0; reading goes on after an unknown
// option (POSIX.1-2024 getopt).
#include "test.h"
#include "getopt_prelude.h"
int main(void) {
    char *a[] = { "p", "-x", "-a", NULL }, *b[] = { "p", "-o", NULL }, *c[] = { "p", "-:", NULL }, *d[] = { "p", "-axb", NULL };
    run(3, a, "abo:"); run(2, b, "abo:"); run(2, c, "abo:"); nl();
    run(2, b, ":abo:"); run(2, a, ":abo:"); run(2, b, "+:abo:"); run(2, d, ":ab"); nl();
    opterr = 0; run(2, a, "abo:"); run(2, b, "abo:"); opterr = 1; pd(optopt); nl();
    return 0;
}
