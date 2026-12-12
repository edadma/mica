// unistd.h's POSIX.1-2024 constants, each usable in #if: the versions; every mandatory option 202405 or
// greater than zero as the page asks; the per-file options; F_OK, R_OK, W_OK and X_OK, which with
// R_OK|W_OK, R_OK|X_OK and R_OK|W_OK|X_OK are seven distinct values; SEEK_DATA and SEEK_HOLE distinct
// from each other and from SEEK_SET..SEEK_END; O_CLOEXEC and O_CLOFORK as fcntl.h has them; lockf's
// functions, POSIX_CLOSE_RESTART, _POSIX_VDISABLE; XSI not claimed. A line per group.
#include <unistd.h>
#include <stdio.h>
#if _POSIX_VERSION != 202405L || _POSIX2_VERSION != 202405L || defined(_XOPEN_VERSION)
#error the versions
#endif
#if _POSIX_ASYNCHRONOUS_IO != 202405L || _POSIX_BARRIERS != 202405L || _POSIX_CLOCK_SELECTION != 202405L \
    || _POSIX_MAPPED_FILES != 202405L || _POSIX_MEMORY_PROTECTION != 202405L || _POSIX_MONOTONIC_CLOCK != 202405L \
    || _POSIX_READER_WRITER_LOCKS != 202405L || _POSIX_REALTIME_SIGNALS != 202405L || _POSIX_SEMAPHORES != 202405L \
    || _POSIX_SPIN_LOCKS != 202405L || _POSIX_THREAD_SAFE_FUNCTIONS != 202405L || _POSIX_THREADS != 202405L \
    || _POSIX_TIMEOUTS != 202405L || _POSIX_TIMERS != 202405L || _POSIX2_C_BIND != 202405L
#error a mandatory option
#endif
#if _POSIX_JOB_CONTROL <= 0 || _POSIX_REGEXP <= 0 || _POSIX_SAVED_IDS <= 0 || _POSIX_SHELL <= 0 \
    || _POSIX2_CHAR_TERM <= 0 || _POSIX_CHOWN_RESTRICTED == -1 || _POSIX_NO_TRUNC == -1
#error an option greater than zero
#endif
int main(void) {
    int v[7] = {F_OK, R_OK, W_OK, X_OK, R_OK | W_OK, R_OK | X_OK, R_OK | W_OK | X_OK}, i, j, same = 0;
    for (i = 0; i < 7; i++) for (j = i + 1; j < 7; j++) same += v[i] == v[j];
    printf("%ld %ld\n", _POSIX_VERSION, _POSIX2_VERSION);
    printf("%ld %ld %ld %ld %ld %ld %d\n", _POSIX_ADVISORY_INFO, _POSIX_CPUTIME, _POSIX_FSYNC, _POSIX_SYNCHRONIZED_IO,
           (long)_POSIX_DEVICE_CONTROL, (long)_POSIX_SPAWN, _POSIX_TYPED_MEMORY_OBJECTS);
    printf("%d %d %d %d %ld %d %d\n", _POSIX_ASYNC_IO, _POSIX_FALLOC, _POSIX_PRIO_IO, _POSIX_SYNC_IO,
           _POSIX_TIMESTAMP_RESOLUTION, _POSIX2_SYMLINKS, _POSIX_VDISABLE);
    printf("%d %d %d %d %d\n", F_OK, R_OK, W_OK, X_OK, same);
    printf("%d %d %d %d %d\n", SEEK_SET, SEEK_CUR, SEEK_END, SEEK_DATA, SEEK_HOLE);
    printf("%d %d %d %d %d %d %d\n", O_CLOEXEC, O_CLOFORK, F_ULOCK, F_LOCK, F_TLOCK, F_TEST, POSIX_CLOSE_RESTART);
    return 0;
}
