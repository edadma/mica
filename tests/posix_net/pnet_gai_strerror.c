// gai_strerror (POSIX.1-2024 gai_strerror, docs/libc.md § Sockets): each EAI_ value's message, and
// "Unknown error" for a number that is none — 0, the numbers between and past the EAI_ values, and
// positive ones. errno (7) is left as it was, and the same value gives the same string.
#include <netdb.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#define E(n) printf("%s: %s\n", #n, gai_strerror(n))
int main(void) {
    errno = 7;
    E(EAI_AGAIN); E(EAI_BADFLAGS); E(EAI_FAIL); E(EAI_FAMILY); E(EAI_MEMORY); E(EAI_NONAME);
    E(EAI_OVERFLOW); E(EAI_SERVICE); E(EAI_SOCKTYPE); E(EAI_SYSTEM);
    E(0); E(-5); E(-9); E(-13); E(1); E(2); E(INT_MAX); E(INT_MIN);
    printf("%d %d\n", errno, gai_strerror(EAI_FAIL) == gai_strerror(EAI_FAIL));
    return 0;
}
