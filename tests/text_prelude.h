/* For posix_text/ and posix_wchar/: every line a program prints ends in '|', so that no expected
   line ends in a space, which an editor may strip; `pb` prints n bytes as test.h's `pm` does, on
   such a line. Included after test.h. */
static void bar(void) { putchar('|'); putchar('\n'); }
static void pb(const void *p, uint16_t n) { const unsigned char *b = p; uint16_t i; for (i = 0; i < n; i++) pu(b[i]); bar(); }
#define nl() bar()
