// confstr (POSIX.1-2024 confstr, docs/libc.md § Configuration): every _CS_ name, with a buffer of 32
// filled with '#' first — the answer (the bytes with the null), errno (left as it was, 7), and what it
// copied between brackets, or "-" where it answered 0 and copied nothing (a programming environment's
// flags, none being supported). Then the edges: len 0 with a null buffer answers the size and writes
// nothing; _CS_PATH into 5, 1, 13, 14 and 15 bytes is cut to len - 1 and a null, the byte after left
// '#'; a name of nothing (0, one past the last, -1) answers 0 with EINVAL and leaves the buffer.
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
static char b[32];
static void show(const char *s, int name) {
    size_t n;
    memset(b, '#', sizeof b); b[31] = '\0';
    errno = 7; n = confstr(name, b, 32);
    if (n) printf("%s %u %d [%s]\n", s, (unsigned)n, errno, b);
    else printf("%s 0 %d %s\n", s, errno, b[0] == '#' ? "-" : "?");
}
static void cut(size_t len) {
    size_t n;
    memset(b, '#', sizeof b); b[31] = '\0';
    n = confstr(_CS_PATH, b, len);
    printf("%u %u [%s] %c\n", (unsigned)len, (unsigned)n, b, b[len]);
}
static void bad(int name) {
    size_t n;
    memset(b, '#', sizeof b); b[31] = '\0';
    errno = 0; n = confstr(name, b, 32);
    printf("%u %d %c\n", (unsigned)n, errno, b[0]);
}
#define C(n) show(#n, n)
int main(void) {
    C(_CS_PATH);
    C(_CS_POSIX_V8_ILP32_OFF32_CFLAGS); C(_CS_POSIX_V8_ILP32_OFF32_LDFLAGS); C(_CS_POSIX_V8_ILP32_OFF32_LIBS);
    C(_CS_POSIX_V8_ILP32_OFFBIG_CFLAGS); C(_CS_POSIX_V8_ILP32_OFFBIG_LDFLAGS); C(_CS_POSIX_V8_ILP32_OFFBIG_LIBS);
    C(_CS_POSIX_V8_LP64_OFF64_CFLAGS); C(_CS_POSIX_V8_LP64_OFF64_LDFLAGS); C(_CS_POSIX_V8_LP64_OFF64_LIBS);
    C(_CS_POSIX_V8_LPBIG_OFFBIG_CFLAGS); C(_CS_POSIX_V8_LPBIG_OFFBIG_LDFLAGS); C(_CS_POSIX_V8_LPBIG_OFFBIG_LIBS);
    C(_CS_POSIX_V8_THREADS_CFLAGS); C(_CS_POSIX_V8_THREADS_LDFLAGS); C(_CS_POSIX_V8_WIDTH_RESTRICTED_ENVS);
    C(_CS_V8_ENV);
    C(_CS_POSIX_V7_ILP32_OFF32_CFLAGS); C(_CS_POSIX_V7_ILP32_OFF32_LDFLAGS); C(_CS_POSIX_V7_ILP32_OFF32_LIBS);
    C(_CS_POSIX_V7_ILP32_OFFBIG_CFLAGS); C(_CS_POSIX_V7_ILP32_OFFBIG_LDFLAGS); C(_CS_POSIX_V7_ILP32_OFFBIG_LIBS);
    C(_CS_POSIX_V7_LP64_OFF64_CFLAGS); C(_CS_POSIX_V7_LP64_OFF64_LDFLAGS); C(_CS_POSIX_V7_LP64_OFF64_LIBS);
    C(_CS_POSIX_V7_LPBIG_OFFBIG_CFLAGS); C(_CS_POSIX_V7_LPBIG_OFFBIG_LDFLAGS); C(_CS_POSIX_V7_LPBIG_OFFBIG_LIBS);
    C(_CS_POSIX_V7_THREADS_CFLAGS); C(_CS_POSIX_V7_THREADS_LDFLAGS); C(_CS_POSIX_V7_WIDTH_RESTRICTED_ENVS);
    C(_CS_V7_ENV);
    errno = 7; printf("%u %d\n", (unsigned)confstr(_CS_PATH, NULL, 0), errno);
    memset(b, '#', sizeof b); printf("%u %c\n", (unsigned)confstr(_CS_PATH, b, 0), b[0]);
    cut(5); cut(1); cut(13); cut(14); cut(15);
    bad(0); bad(_CS_V7_ENV + 1); bad(-1);
    return 0;
}
