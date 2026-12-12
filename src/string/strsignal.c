/* strsignal: a message naming the signal signum (POSIX.1-2024), in the "C" locale's words: one per
   signal, "Real-time signal n" for the realtime signal SIGRTMIN + n, written into one array the next
   call may write again, and "Unknown signal" for a number that is no signal. errno is left
   alone. */
#include <string.h>
#include <signal.h>

static const char *const messages[32] = {
    0, "Hangup", "Interrupt", "Quit", "Illegal instruction", "Trace/breakpoint trap", "Aborted", "Bus error",
    "Floating-point exception", "Killed", "User defined signal 1", "Segmentation fault", "User defined signal 2",
    "Broken pipe", "Alarm clock", "Terminated",
    0, "Child exited", "Continued", "Stopped (signal)", "Stopped", "Stopped (tty input)", "Stopped (tty output)",
    "Urgent I/O condition",
    "CPU time limit exceeded", "File size limit exceeded", "Virtual timer expired", 0, "Window changed", 0, 0,
    "Bad system call"
};

char *strsignal(int signum)
{
    static char realtime[] = "Real-time signal 0";

    if (signum >= SIGRTMIN && signum <= SIGRTMAX) {
        realtime[sizeof realtime - 2] = (char)('0' + (signum - SIGRTMIN));
        return realtime;
    }
    if ((unsigned)signum < 32 && messages[signum])
        return (char *)messages[signum];
    return (char *)"Unknown signal";
}
