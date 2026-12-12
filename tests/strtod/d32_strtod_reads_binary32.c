// strtof reads every input to the binary32 host strtof gave, correctly rounded once, with ERANGE and the
// end where it put them, under either `double`; under a binary32 `double` strtod, strtold and atof answer the
// same bits (the program says when one does not). The inputs: halfway cases between floats either side
// of a tie (ties to even), the least subnormal and exactly half of it, the edge between the subnormals
// and FLT_MIN, the halfway point between FLT_MAX and 2^128 (an overflow) and just below it, overflow and
// underflow, Paxson-style hard cases for binary32, a halfway case decided by its 136th digit, past the
// 120 the binary32 strtod keeps, hexadecimal ties, and the subject sequence's edges.
#include "test.h"
#include <errno.h>
static const char *in[] = {
    "16777217",
    "16777219",
    "1.00000005960464477539062500",
    "1.000000059604644775390625001",
    "0.99999997019767761230468750",
    "0.999999970197677612304687499",
    "1.4012984643248170709e-45",
    "7.00649232162408535461864791644958065640130970938257885878534141944895541342930300743319094181060791015625e-46",
    "7.006492321624085354618647916449580656401309709382578858785341419448955413429303007433190941810607910156251e-46",
    "1.1754942807573642917e-38",
    "1.17549428075736429e-38",
    "340282356779733661637539395458142568448",
    "340282356779733661637539395458142568447.999",
    "1e39",
    "-1e39",
    "1e-50",
    "-0",
    "7.038531e-26",
    "8.589973e9",
    "1.00000017881393432617187499",
    "3.4028234664e38",
    "1.000000059604644775390625000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001",
    "0x1.000001p0",
    "0x1.000003p0",
    "0x1p-150",
    "0x1.8p-149",
    "inf",
    "-nan",
    "  +2.5e+0x",
    ".e1",
    "1e",
    "0.1",
    "3.14159265358979",
    "1.17549435082228750796873653722224568e-38",
    "5.87747175411143753984368268611122838909894502185063954410141475110931099e-39",
    0 };
int main(void) {
    int i;
    for (i = 0; in[i]; i++) {
        char *end;
        float f;
        unsigned long u;
        errno = 0;
        f = strtof(in[i], &end);
        memcpy(&u, &f, 4);
        printf("%08lX %d %d\n", u, errno == ERANGE, (int)(end - in[i]));
#if __SIZEOF_DOUBLE__ == 4
        {
            double d = strtod(in[i], 0), a = atof(in[i]);
            long double l = strtold(in[i], 0);
            if (memcmp(&d, &f, 4) || memcmp(&a, &f, 4) || memcmp(&l, &f, 4))
                printf("strtod, strtold or atof differs\n");
        }
#endif
    }
    return 0;
}
