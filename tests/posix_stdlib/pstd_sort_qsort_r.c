// `qsort_r` hands its arg to every comparison as the third argument: the comparison counts its calls
// there and reads which way to sort; 0 and 1 elements make no call; elements of 3 bytes sort whole
// (POSIX.1-2024 qsort_r).
#include "test.h"
#include "posix_prelude.h"
struct how { int calls; int down; };
static int cmp(const void *a, const void *b, void *arg) {
    struct how *h = arg;
    int d = *(const int *)a - *(const int *)b;
    h->calls++;
    return h->down ? -d : d;
}
static int cmp3(const void *a, const void *b, void *arg) {
    (void)arg;
    return *(const unsigned char *)a - *(const unsigned char *)b;
}
int main(void) {
    int v[6] = { 5, 3, 9, 1, 7, 3 }, i;
    unsigned char t[12] = { 3, 'c', 'C', 1, 'a', 'A', 4, 'd', 'D', 2, 'b', 'B' };
    struct how h = { 0, 0 };
    qsort_r(v, 6, sizeof(int), cmp, &h); for (i = 0; i < 6; i++) pd(v[i]); pd(h.calls > 0);
    h.down = 1; qsort_r(v, 6, sizeof(int), cmp, &h); for (i = 0; i < 6; i++) pd(v[i]); nl();
    h.calls = 0; qsort_r(v, 0, sizeof(int), cmp, &h); qsort_r(v, 1, sizeof(int), cmp, &h); pd(h.calls);
    qsort_r(t, 4, 3, cmp3, NULL); pm(t, 12);
    return 0;
}
