/* posix_ipc/'s helpers for aio.h, after test.h and fd_prelude.h, with aio.h, errno.h and unistd.h
   included. pread and pwrite, over which aio_read and aio_write work, are the program's own here,
   written over lseek, read and write as POSIX describes them: EBADF for a descriptor that is not
   open, EINVAL for a negative offset, the file's own offset put back. E prints an answer and errno,
   7 before the call; st an operation's error and return statuses; text n bytes and a space; got is
   an SA_SIGINFO handler printing s, the signal, si_code and the value; catch sets it for a signal. */
ssize_t pread(int fd, void *buf, size_t n, off_t off) {
    off_t was = lseek(fd, 0, SEEK_CUR);
    ssize_t r;

    if (was == -1) return -1;
    if (off < 0) { errno = EINVAL; return -1; }
    lseek(fd, off, SEEK_SET); r = read(fd, buf, n); lseek(fd, was, SEEK_SET);
    return r;
}
ssize_t pwrite(int fd, const void *buf, size_t n, off_t off) {
    off_t was = lseek(fd, 0, SEEK_CUR);
    ssize_t r;

    if (was == -1) return -1;
    if (off < 0) { errno = EINVAL; return -1; }
    lseek(fd, off, SEEK_SET); r = write(fd, buf, n); lseek(fd, was, SEEK_SET);
    return r;
}
#define E(x) (errno = 7, pd((int16_t)(x)), pd(errno))
static void st(struct aiocb *cb) { pd(aio_error(cb)); pd((int16_t)aio_return(cb)); }
static void text(const char *p, int n) { int i; for (i = 0; i < n; i++) putchar(p[i]); putchar(' '); }
static void got(int sig, siginfo_t *si, void *ctx) { (void)ctx; ps("s"); pd(sig); pd(si->si_code); pd(si->si_value.sival_int); }
static void catch(int sig) {
    struct sigaction a;

    memset(&a, 0, sizeof a); a.sa_sigaction = got; sigemptyset(&a.sa_mask); a.sa_flags = SA_SIGINFO;
    sigaction(sig, &a, NULL);
}
