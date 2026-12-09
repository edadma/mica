#include <errno.h>
static void pt(const char *t) { ps(t ? t : "N"); putchar(' '); }
static void exhaust(void) { while (malloc(256)); while (malloc(16)); while (malloc(0)); }

