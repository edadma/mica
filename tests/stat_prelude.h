/* posix_stat/'s helpers, after test.h, tm_prelude.h and fd_prelude.h: po prints a mode in octal; pst
   prints every member of a file's status, in struct stat's order (st_dev, st_ino, st_mode, st_nlink,
   st_uid, st_gid, st_rdev, st_size, the three times' seconds and nanoseconds, st_blksize, st_blocks);
   fill sets each byte of one to 0x5A, and untouched says whether each still is. */
#include <sys/stat.h>
static void po(unsigned long v) { char b[12]; int n = 0; do { b[n++] = (char)('0' + (v & 7)); v >>= 3; } while (v); while (n) putchar(b[--n]); putchar(' '); }
static void pst(const struct stat *s) {
    pll(s->st_dev); pll(s->st_ino); po(s->st_mode); pll(s->st_nlink); pll(s->st_uid); pll(s->st_gid); pll(s->st_rdev);
    pll(s->st_size); pll(s->st_atim.tv_sec); pll(s->st_atim.tv_nsec); pll(s->st_mtim.tv_sec); pll(s->st_mtim.tv_nsec);
    pll(s->st_ctim.tv_sec); pll(s->st_ctim.tv_nsec); pll(s->st_blksize); pll(s->st_blocks);
}
static void fill(struct stat *s) { memset(s, 0x5A, sizeof *s); }
static int untouched(const struct stat *s) { const unsigned char *b = (const unsigned char *)s; size_t i; for (i = 0; i < sizeof *s; i++) if (b[i] != 0x5A) return 0; return 1; }
