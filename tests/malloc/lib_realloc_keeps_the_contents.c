// Contents survive `realloc` moving, shrinking and growing, as far as both sizes reach.
#include "test.h"
int main(void) {
    unsigned char *p = malloc(10), *g = malloc(10);
    int i;
    for (i = 0; i < 10; i++) p[i] = (unsigned char)(i + 1);
    p = realloc(p, 100); pm(p, 10);
    for (i = 10; i < 100; i++) p[i] = (unsigned char)i;
    p = realloc(p, 4); pm(p, 4);
    p = realloc(p, 50); pm(p, 4);
    for (i = 4; i < 50; i++) p[i] = (unsigned char)(200 - i);
    p = realloc(p, 300); pm(p + 44, 6);
    p = realloc(p, 7); pm(p, 7);
    free(p); free(g);
    return 0;
}
