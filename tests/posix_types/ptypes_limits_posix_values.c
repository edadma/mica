// limits.h's POSIX.1-2024 values: LONG_BIT and WORD_BIT (int's width); the _POSIX_, _POSIX2_ and
// _XOPEN_ minimum values exactly as the page gives them; the limits yalibc states, each at least its
// minimum (atexit's 32, PATH_MAX 256 and NAME_MAX 255 among them) and TEXTDOMAIN_MAX NAME_MAX - 3; the
// utility limits; getentropy's, the catalogues' and NSIG_MAX (sigset_t's 64 bits) and NZERO. Each usable
// in #if. A line per group.
#include <limits.h>
#include <stdio.h>
#if PATH_MAX < _POSIX_PATH_MAX || NAME_MAX < _POSIX_NAME_MAX || WORD_BIT < 16 || LONG_BIT != 32
#error a limit below its minimum
#endif
int main(void) {
    printf("%d %d\n", LONG_BIT, WORD_BIT);
    printf("%ld %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n", _POSIX_CLOCKRES_MIN, _POSIX_AIO_LISTIO_MAX,
           _POSIX_AIO_MAX, _POSIX_ARG_MAX, _POSIX_CHILD_MAX, _POSIX_DELAYTIMER_MAX, _POSIX_HOST_NAME_MAX,
           _POSIX_LINK_MAX, _POSIX_LOGIN_NAME_MAX, _POSIX_MAX_CANON, _POSIX_MAX_INPUT, _POSIX_MQ_OPEN_MAX,
           _POSIX_MQ_PRIO_MAX, _POSIX_NAME_MAX, _POSIX_NGROUPS_MAX, _POSIX_OPEN_MAX, _POSIX_PATH_MAX, _POSIX_PIPE_BUF);
    printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n", _POSIX_RE_DUP_MAX, _POSIX_RTSIG_MAX,
           _POSIX_SEM_NSEMS_MAX, _POSIX_SEM_VALUE_MAX, _POSIX_SIGQUEUE_MAX, _POSIX_SSIZE_MAX, _POSIX_SS_REPL_MAX,
           _POSIX_STREAM_MAX, _POSIX_SYMLINK_MAX, _POSIX_SYMLOOP_MAX, _POSIX_THREAD_DESTRUCTOR_ITERATIONS,
           _POSIX_THREAD_KEYS_MAX, _POSIX_THREAD_THREADS_MAX, _POSIX_TIMER_MAX, _POSIX_TTY_NAME_MAX,
           _POSIX_TZNAME_MAX, SSIZE_MAX == _POSIX_SSIZE_MAX);
    printf("%d %d %d %d %d %d %d %d %d %d %d %d\n", _POSIX2_BC_BASE_MAX, _POSIX2_BC_DIM_MAX, _POSIX2_BC_SCALE_MAX,
           _POSIX2_BC_STRING_MAX, _POSIX2_CHARCLASS_NAME_MAX, _POSIX2_COLL_WEIGHTS_MAX, _POSIX2_EXPR_NEST_MAX,
           _POSIX2_LINE_MAX, _POSIX2_RE_DUP_MAX, _XOPEN_IOV_MAX, _XOPEN_NAME_MAX, _XOPEN_PATH_MAX);
    printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n", AIO_LISTIO_MAX, AIO_MAX, AIO_PRIO_DELTA_MAX,
           ATEXIT_MAX, DELAYTIMER_MAX, HOST_NAME_MAX, IOV_MAX, LOGIN_NAME_MAX, PTHREAD_DESTRUCTOR_ITERATIONS,
           PTHREAD_KEYS_MAX, PTHREAD_STACK_MIN, RTSIG_MAX, SEM_NSEMS_MAX, SEM_VALUE_MAX, SIGQUEUE_MAX, SYMLOOP_MAX,
           TIMER_MAX, TTY_NAME_MAX, TZNAME_MAX);
    printf("%d %d %d %d %d %d %d %d %d %d\n", FILESIZEBITS, LINK_MAX, MAX_CANON, MAX_INPUT, NAME_MAX, PATH_MAX,
           PIPE_BUF, SYMLINK_MAX, TEXTDOMAIN_MAX, TEXTDOMAIN_MAX == NAME_MAX - 3);
    printf("%d %d %d %d %d %d %d %d %d %d\n", BC_BASE_MAX, BC_DIM_MAX, BC_SCALE_MAX, BC_STRING_MAX,
           CHARCLASS_NAME_MAX, COLL_WEIGHTS_MAX, EXPR_NEST_MAX, LINE_MAX, NGROUPS_MAX, RE_DUP_MAX);
    printf("%d %d %d %d %d %d %d %d\n", GETENTROPY_MAX, NL_ARGMAX, NL_LANGMAX, NL_MSGMAX, NL_SETMAX, NL_TEXTMAX,
           NSIG_MAX, NZERO);
    return 0;
}
