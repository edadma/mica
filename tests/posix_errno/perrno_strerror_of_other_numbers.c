// strerror of a number errno.h does not define answers "Unknown error": 0, -1, the numbers between two
// defined ones (15, 41, 96, 117, 129), the first past the last (132), 254, 255 (the byte that ends the
// message table), 256 and 257 (a defined number's low byte would be 1), and 32767, with INT_MAX and INT_MIN. The answer is the
// same string each time (one pointer).
#include "test.h"
#include <errno.h>
#include <string.h>
#include <limits.h>
int main(void) {
    pd(0); ps(strerror(0)); nl();
    pd(-1); ps(strerror(-1)); nl();
    pd(15); ps(strerror(15)); nl();
    pd(41); ps(strerror(41)); nl();
    pd(44); ps(strerror(44)); nl();
    pd(66); ps(strerror(66)); nl();
    pd(96); ps(strerror(96)); nl();
    pd(108); ps(strerror(108)); nl();
    pd(117); ps(strerror(117)); nl();
    pd(127); ps(strerror(127)); nl();
    pd(129); ps(strerror(129)); nl();
    pd(132); ps(strerror(132)); nl();
    pd(254); ps(strerror(254)); nl();
    pd(255); ps(strerror(255)); nl();
    pd(256); ps(strerror(256)); nl();
    pd(257); ps(strerror(257)); nl();
    pd(32767); ps(strerror(32767)); nl();
    ps(strerror(INT_MAX)); nl();
    ps(strerror(INT_MIN)); nl();
    pd(strerror(0) == strerror(255)); pd(strerror(-1) == strerror(INT_MAX)); pd(strerror(ENOENT) == strerror(0)); nl();
    return 0;
}
