// time answers the calendar time and stores it through a non-null pointer; with the emulator's time
// fixed it is that time, a second later every 300,000 instructions.
#include "test.h"
#include "time_time_prelude.h"
int main(void) {
    time_t t = 0, u;
    volatile long i;
    pll(time(&t)); pll(t); pll(time(NULL)); nl();
    for (i = 0; i < 40000; i++)
        ;
    u = time(NULL);
    pd(u - t >= 1); pd(u - t < 60); nl();
    return 0;
}
