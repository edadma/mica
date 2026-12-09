static uint16_t calls;
static int cmp16(const void *a, const void *b) {
    int16_t x = *(const int16_t *)a, y = *(const int16_t *)b;
    calls++;
    return x < y ? -1 : x > y;
}
static void pa(const int16_t *a, uint16_t n) { uint16_t i; for (i = 0; i < n; i++) pd(a[i]); nl(); }

