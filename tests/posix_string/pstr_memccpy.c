// `memccpy` copies up to and including the first (unsigned char)c and answers the byte after its copy,
// or a null pointer when c is not among the n bytes: c found first, last and one past the end, n of 0,
// c the NUL, and c given as a negative char (POSIX.1-2024 memccpy).
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    char b[8];
    unsigned char hi[3] = { 'a', 0xE9, 'b' };
    memset(b, 'x', 8); pp(memccpy(b, "hello", 'l', 5), b); pm(b, 5);
    memset(b, 'x', 8); pp(memccpy(b, "hello", 'z', 5), b); pm(b, 6);
    memset(b, 'x', 8); pp(memccpy(b, "hello", 'o', 5), b); pm(b, 6);
    memset(b, 'x', 8); pp(memccpy(b, "hello", 'o', 4), b); pm(b, 5);
    memset(b, 'x', 8); pp(memccpy(b, "hello", 'h', 0), b); pm(b, 1);
    memset(b, 'x', 8); pp(memccpy(b, "a\0b", 0, 3), b); pm(b, 3);
    memset(b, 'x', 8); pp(memccpy(b, hi, (signed char)0xE9, 3), b); pm(b, 3);
    memset(b, 'x', 8); pp(memccpy(b, hi, 0xE9 + 256, 3), b); pm(b, 3);
    return 0;
}
