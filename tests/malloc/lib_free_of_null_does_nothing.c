// `free(NULL)` does nothing, before any allocation and between them.
#include "test.h"
int main(void) {
    char *p;
    free(NULL);
    p = malloc(4); p[0] = 'o'; p[1] = 'k'; p[2] = 0;
    free(NULL);
    ps(p); free(p); nl();
    return 0;
}
