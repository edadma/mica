#include <errno.h>
static void sl(const char *s, int base) { char *end; long v; errno = 0; v = strtol(s, &end, base); printf("%ld %d %d|", v, (int)(end - s), errno); }
static void su(const char *s, int base) { char *end; unsigned long v; errno = 0; v = strtoul(s, &end, base); printf("%lu %d %d|", v, (int)(end - s), errno); }

