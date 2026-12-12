// ftok makes its key of the file's status and the low 8 bits of id (POSIX.1-2024 ftok): from the high
// byte down, id's low 8 bits, the low 8 of st_dev and the low 16 of st_ino, read through stat — here
// over the program's own file status hook (README.md § Porting), which says what device and serial
// number a file has. The same file and id give the same key, another id or another file another
// key, and an id's bits above the eighth change nothing; errno is left as it was (7). A file stat
// cannot open is (key_t)-1 with stat's ENOENT (2), and no fd is left open: the next open answers 3.
// Each line of a key: whether it is -1, its three parts, errno.
#include <sys/ipc.h>
#include <sys/stat.h>
#include <errno.h>
#include <fcntl.h>
#include "test.h"
#include "fd_prelude.h"
static unsigned dev;
static unsigned long ino;
int __yalibc_fstat(int fd, struct stat *st) {
    (void)fd;
    memset(st, 0, sizeof *st); st->st_dev = dev; st->st_ino = ino;
    return 0;
}
static key_t key(const char *path, int id) {
    key_t k;
    unsigned long u;

    errno = 7; k = ftok(path, id); u = (unsigned long)k;
    pd(k == (key_t)-1); pu((uint16_t)(u >> 24 & 0xff)); pu((uint16_t)(u >> 16 & 0xff)); pu((uint16_t)(u & 0xffff)); pd(errno); eol();
    return k;
}
int main(void) {
    key_t a, b, c, d, e;

    dev = 0x0305; ino = 0x12345678UL;
    a = key("f", 1); b = key("f", 1); c = key("f", 2); d = key("f", 0x101); key("f", 0); key("f", 0xFF);
    ino = 2; e = key("g", 1);
    dev = 6; key("g", 'a');
    pd(a == b); pd(a != c); pd(a == d); pd(a != e); eol();
    key("missing", 1); key("", 1);
    pd(open("f", O_RDONLY)); eol();
    return 0;
}
