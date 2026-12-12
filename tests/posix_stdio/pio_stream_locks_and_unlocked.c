// The stream locks and the _unlocked functions (POSIX.1-2024 flockfile, getc_unlocked): flockfile and
// funlockfile return, however many times each is called; ftrylockfile answers 0 for any stream,
// locked already or not; and getc_unlocked, getchar_unlocked, putc_unlocked and putchar_unlocked are
// getc, getchar, putc and putchar — the byte or EOF, a byte pushed back read first, the byte written
// answered as an unsigned char.
#include "test.h"
#define nl() ps(".\n")
int main(void) {
    flockfile(stdin); flockfile(stdin); pd(ftrylockfile(stdin)); pd(ftrylockfile(stdout)); pd(ftrylockfile(stderr));
    pd(getc_unlocked(stdin)); pd(getchar_unlocked()); pd(ungetc('x', stdin)); pd(getchar_unlocked());
    pd(getc_unlocked(stdin)); pd(getc_unlocked(stdin)); pd(getchar_unlocked()); pd(feof(stdin) != 0);
    funlockfile(stdin); funlockfile(stdin); funlockfile(stdin); funlockfile(stdout); funlockfile(stderr);
    funlockfile(stdin); nl();
    flockfile(stdout); pd(putc_unlocked('a', stdout)); pd(putchar_unlocked('b')); pd(putc_unlocked(0x141, stdout));
    pd(putchar_unlocked(0x142)); funlockfile(stdout); nl();
    return 0;
}
