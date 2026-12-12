// One process and no other program: fork and _Fork are EAGAIN (11); the seven exec functions fail
// as POSIX.1-2024's exec page requires, the process going on: ENOENT (2) for a file that is not
// there (the root holds prog and dir/inside only) and for an empty path, ENOEXEC (8) for a file
// that is, no format of program being recognised, EACCES (13) for a directory, and for fexecve
// EBADF (9) for a descriptor that is not open — never opened, negative, or closed — and ENOEXEC
// for an open file's. wait, waitpid and waitid find no child, ECHILD (10), whatever they
// name and with WNOHANG too, storing nothing — after EINVAL (22) for options that are not waitpid's,
// and for waitid an idtype that is none, options asking for no state, or a bit that is not its own.
// popen is EAGAIN for "r", "w", "re" and "we" and EINVAL for any other mode; pclose is ECHILD and
// leaves the stream open.
#include "test.h"
#include "fd_prelude.h"
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <errno.h>
#define E(x) (errno = 0, r = (int)(x), pd(r), pd(errno))
#define P(m) (errno = 0, f = popen("ls", m), pd(f == NULL), pd(errno))
int main(void) {
    int r, fd, st = 77;
    char *argv[] = { "prog", NULL }, *envp[] = { NULL };
    siginfo_t si;
    FILE *f;

    E(fork()); E(_Fork()); eol();
    E(execl("/bin/sh", "sh", (char *)0)); E(execle("/bin/sh", "sh", (char *)0, envp)); E(execlp("sh", "sh", (char *)0));
    E(execv("/bin/sh", argv)); E(execve("/bin/sh", argv, envp)); E(execvp("sh", argv)); E(fexecve(99, argv, envp)); eol();
    E(execl("", "sh", (char *)0)); E(execle("", "sh", (char *)0, envp)); E(execlp("", "sh", (char *)0));
    E(execv("", argv)); E(execve("", argv, envp)); E(execvp("", argv)); E(fexecve(-1, argv, envp)); eol();
    fd = open("prog", O_RDONLY);
    E(execl("prog", "prog", (char *)0)); E(execle("/prog", "prog", (char *)0, envp)); E(execlp("prog", "prog", (char *)0));
    E(execv("prog", argv)); E(execve("dir/inside", argv, envp)); E(execvp("dir/inside", argv)); E(fexecve(fd, argv, envp)); eol();
    close(fd);
    E(execv("dir", argv)); E(execvp("dir", argv)); E(execve("dir/none", argv, envp)); E(fexecve(fd, argv, envp)); eol();
    E(wait(&st)); E(wait(NULL)); E(waitpid(-1, &st, 0)); E(waitpid(0, &st, WNOHANG));
    E(waitpid(1, NULL, WUNTRACED | WCONTINUED)); E(waitpid(-2, &st, 0)); E(waitpid(-1, &st, 64)); pd(st); eol();
    memset(&si, 0, sizeof si);
    E(waitid(P_ALL, 0, &si, WEXITED)); E(waitid(P_PID, 1, &si, WEXITED | WNOHANG));
    E(waitid(P_PGID, 1, &si, WSTOPPED | WCONTINUED | WNOWAIT));
    E(waitid(P_ALL, 0, &si, 0)); E(waitid(P_ALL, 0, &si, WNOHANG)); E(waitid(P_ALL, 0, &si, WEXITED | 64));
    E(waitid((idtype_t)3, 0, &si, WEXITED)); pd(si.si_signo); eol();
    P("r"); P("w"); P("re"); P("we"); P(""); P("x"); P("rw"); P("r+"); P("ree"); eol();
    E(pclose(stdout)); ps("still open"); eol();
    return 0;
}
