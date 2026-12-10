// regerror (POSIX.1-2024): the message for each code, cut to errbuf_size - 1 bytes and a NUL, nothing
// written when errbuf_size is 0 (errbuf may then be NULL), and always the size of the whole message
// with its NUL. A code of no meaning has a message too. regfree leaves errno as it was (Defect 385).
#include "test.h"
#include "regex_prelude.h"
#include <errno.h>
static char b[64];
static void fill(void) { memset(b, 'x', sizeof b - 1); b[sizeof b - 1] = '\0'; }
int main(void) {
    int i;
    for (i = -1; i <= 14; i++) { fill(); pd((int16_t)regerror(i, NULL, b, sizeof b)); ps(b); en(); }
    // the bytes after the NUL are the 'x' (120) fill() left
    fill(); pd((int16_t)regerror(REG_NOMATCH, NULL, b, 1)); pu((uint16_t)strlen(b)); pd(b[1]); en();
    fill(); pd((int16_t)regerror(REG_NOMATCH, NULL, b, 9)); ps(b); putchar(' '); pd(b[8]); pd(b[9]); en();
    fill(); pd((int16_t)regerror(REG_NOMATCH, NULL, b, 8)); ps(b); putchar(' '); pd(b[7]); pd(b[8]); en();
    fill(); pd((int16_t)regerror(REG_NOMATCH, NULL, b, 0)); pd(b[0]); en();
    pd((int16_t)regerror(REG_BADRPT, NULL, NULL, 0)); en();
    pd(regcomp(&rx, "a{", REG_EXTENDED)); fill(); pd((int16_t)regerror(REG_EBRACE, &rx, b, sizeof b)); ps(b); en();
    pd(regcomp(&rx, "(a)\\1", REG_EXTENDED));
    errno = EDOM;
    regfree(&rx);
    pd(errno); en();
    errno = 0;
    pd(regcomp(&rx, "", 0));
    regfree(&rx);
    pd(errno);
    // a second regfree, which POSIX leaves undefined, does nothing here
    regfree(&rx);
    pd(errno); en();
    return 0;
}
