/* A program of alarm and the signal waits links their members and nothing of the timers': the waits
   reach the timers only through a pointer timer_create sets. alarm-without-timers.links names them. */
#include <signal.h>
#include <unistd.h>

static volatile sig_atomic_t rang;

static void ring(int sig) {
    (void)sig;
    rang = 1;
}

int main(void) {
    struct sigaction a;

    a.sa_handler = ring;
    sigemptyset(&a.sa_mask);
    a.sa_flags = 0;
    sigaction(SIGALRM, &a, 0);
    alarm(1);
    pause();
    return rang ? 0 : 1;
}
