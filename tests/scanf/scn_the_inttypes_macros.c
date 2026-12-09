// `inttypes.h`'s `SCN` macros store each type at its own width, the bytes beside it untouched (C99
// §7.8.1).
#include "test.h"
#include "scan_prelude.h"
#include <inttypes.h>
int main(void) {
    int8_t a8[3] = { 7, 7, 7 };
    int16_t a16[3] = { 7, 7, 7 };
    int32_t a32 = 0;
    int64_t a64 = 0;
    uint8_t u8 = 0;
    intmax_t m = 0;
    intptr_t p[3] = { 7, 7, 7 };
    uint_fast16_t f16 = 0;
    pd(sscanf("-5 300 -70000 -9000000000 255 -3 -2 65535", "%" SCNd8 " %" SCNi16 " %" SCNd32 " %" SCNd64 " %" SCNu8 " %" SCNdMAX
        " %" SCNdPTR " %" SCNuFAST16, &a8[1], &a16[1], &a32, &a64, &u8, &m, &p[1], &f16));
    pd(a8[0]); pd(a8[1]); pd(a8[2]); pd(a16[0]); pd(a16[1]); pd(a16[2]); printf("%" PRId32 " %" PRId64 " ", a32, a64); pu(u8);
    printf("%" PRIdMAX " ", m); pd(p[0]); pd(p[1]); pd(p[2]); pu(f16);
    pd(sscanf("ff 17 777", "%" SCNx8 " %" SCNo16 " %" SCNxLEAST32, &u8, &a16[0], &a32)); pu(u8); pd(a16[0]); printf("%" PRId32, a32); nl();
    return 0;
}
