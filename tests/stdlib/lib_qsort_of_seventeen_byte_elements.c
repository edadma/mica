// Records of an odd size larger than any register, sorted by key with the tag carried along;
// packed, so the host's are 17 bytes too.
#include "test.h"
#include "stdlib_prelude.h"
#pragma pack(1)
struct rec { char tag; char pad[14]; int16_t key; };
static int by_key(const void *a, const void *b) {
    int16_t x = ((const struct rec *)a)->key, y = ((const struct rec *)b)->key;
    return x < y ? -1 : x > y;
}
int main(void) {
    struct rec r[6];
    int16_t keys[6] = { 300, -2, 77, 1000, 0, 76 };
    int i;
    for (i = 0; i < 6; i++) { memset(r[i].pad, i, sizeof r[i].pad); r[i].tag = 'a' + i; r[i].key = keys[i]; }
    qsort(r, 6, sizeof r[0], by_key);
    pu(sizeof r[0]);
    for (i = 0; i < 6; i++) { putchar(r[i].tag); pd(r[i].key); pu(r[i].pad[0] == r[i].tag - 'a' && r[i].pad[13] == r[i].tag - 'a'); }
    nl();
    return 0;
}
