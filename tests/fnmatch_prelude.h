#include <fnmatch.h>
static void m(const char *p, const char *s, int f) { pd(fnmatch(p, s, f)); }
