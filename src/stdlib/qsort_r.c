/* qsort_r: qsort with arg handed to every comparison as its third argument (POSIX.1-2024 qsort_r): the
   nel elements of width bytes at base put in the order compar gives. It is qsort's heapsort — at most
   about 2 n log2 n comparisons whatever the input, no recursion and no memory beyond its frame — so
   equal elements may end in any order. */
#include <stdlib.h>

typedef int (*compare_fn)(const void *, const void *, void *);

/* Exchanges the size bytes at a and at b. */
static void swap(unsigned char *a, unsigned char *b, size_t size)
{
    while (size--) {
        unsigned char t = *a;

        *a++ = *b;
        *b++ = t;
    }
}

/* Moves the element at byte offset root down the heap in the first end bytes until neither child is
   greater: the children of r are at 2r + size and 2r + 2 size. */
static void sift(unsigned char *base, size_t root, size_t end, size_t size, compare_fn compar, void *arg)
{
    while (end > size && root <= (end - size - 1) / 2) {
        size_t child = 2 * root + size;

        if (child + size < end && compar(base + child, base + child + size, arg) < 0)
            child += size;
        if (compar(base + root, base + child, arg) >= 0)
            return;
        swap(base + root, base + child, size);
        root = child;
    }
}

void qsort_r(void *base, size_t nel, size_t width, int (*compar)(const void *, const void *, void *), void *arg)
{
    unsigned char *b = base;
    size_t end = nel * width;
    size_t root = nel / 2 * width;

    while (root > 0) {
        root -= width;
        sift(b, root, end, width, compar, arg);
    }
    while (end > width) {
        end -= width;
        swap(b, b + end, width);
        sift(b, 0, end, width, compar, arg);
    }
}
