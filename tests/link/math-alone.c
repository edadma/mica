/* A program that computes and exits with what it computed links math's members and nothing of the
   streams, the locale, the signals or the threads: math-alone.links names them. */
#include <math.h>

int main(void) {
    volatile double x = 2.0;

    return sqrt(x) * sin(x) > 1.0 ? 0 : 1;
}
