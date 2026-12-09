// The target is little-endian: the le conversions are the value, cast to the width, and the be ones
// swap its bytes, so a value made big-endian lies most significant byte first in memory; each macro
// reads its argument once; BYTE_ORDER is LITTLE_ENDIAN in #if (POSIX.1-2024 endian.h).
#include "test.h"
#include "posix_prelude.h"
#include <endian.h>
int main(void) {
    uint32_t v = htobe32(0x11223344ul);
    uint64_t w = htobe64(0x0102030405060708ull);
    int i = 0;
#if BYTE_ORDER == LITTLE_ENDIAN && LITTLE_ENDIAN != BIG_ENDIAN
    ps("le ");
#endif
    pu(htobe16(0x1234)); pu(be16toh(0x3412)); pu(htole16(0x1234)); pu(le16toh(0x12345)); nl();
    pm(&v, 4); printf("%lx %lx %lx \n", (unsigned long)be32toh(v), (unsigned long)htole32(0x11223344ul), (unsigned long)le32toh(0x11223344ul));
    pm(&w, 8); printf("%llx %llx %llx \n", (unsigned long long)be64toh(w), (unsigned long long)htole64(5), (unsigned long long)le64toh(w));
    htobe16(i++); be32toh(i++); htobe64(i++); htole16(i++); pd(i); nl();
    return 0;
}
