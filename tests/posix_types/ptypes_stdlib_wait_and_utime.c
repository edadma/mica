// stdlib.h's wait-status macros over statuses as Linux encodes them, and sys/stat.h's UTIME_ values.
// Each status line: WIFEXITED, WEXITSTATUS, WIFSIGNALED, WTERMSIG, WCOREDUMP, WIFSTOPPED, WSTOPSIG — an
// exit of 0, of 3 and of 255; a SIGKILL; a SIGSEGV with a core dump; a stop by SIGSTOP (19). Then WNOHANG
// and WUNTRACED, distinct bits; UTIME_NOW and UTIME_OMIT distinct and outside 0..999999999, so neither
// is a count of nanoseconds.
#include <stdlib.h>
#include <sys/stat.h>
#include <stdio.h>
static void st(int s) {
    printf("%d %d %d %d %d %d %d\n", WIFEXITED(s), WEXITSTATUS(s), WIFSIGNALED(s), WTERMSIG(s), WCOREDUMP(s),
           WIFSTOPPED(s), WSTOPSIG(s));
}
int main(void) {
    st(0); st(3 << 8); st((int)0xFF00); st(9); st(0x80 | 11); st((19 << 8) | 0x7F);
    printf("%d %d %d\n", WNOHANG, WUNTRACED, (WNOHANG & WUNTRACED) == 0);
    printf("%d %d %d\n", UTIME_NOW != UTIME_OMIT, UTIME_NOW > 999999999L, UTIME_OMIT > 999999999L);
    return 0;
}
