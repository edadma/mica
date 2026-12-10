/* posix_fd/'s helpers: eol ends a line with a '.' after the last value's space, so that no line of an
   expectation ends in a space; bytes prints n bytes as pu does, on the same line. */
static void eol(void) { putchar('.'); nl(); }
static void bytes(const void *p, int n) { const unsigned char *b = p; int i; for (i = 0; i < n; i++) pu(b[i]); }
