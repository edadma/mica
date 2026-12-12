// getsubopt (POSIX.1-2024 getsubopt): each call takes one suboption off the list, overwriting its
// comma with a null byte and leaving *optionp after it (or at the end), answers the index of the
// first key equal to its name or -1, and leaves *valuep after its first '=' or null — for a name it
// does not know too. A key is equal, not a prefix either way; an empty suboption has an empty name;
// a trailing comma leaves nothing; and a call at the end of the list takes an empty suboption and
// stays there. Each line: the answer, the suboption as it now reads, its value, and where *optionp is.
#include "test.h"
#define nl() ps(".\n")
static void q(const char *s) { if (!s) { ps("N "); return; } putchar('['); ps(s); ps("] "); }
static void run(char *buf, char *const *keys) {
    char *p = buf, *v, *start;

    while (*p) { start = p; v = buf; pd(getsubopt(&p, keys, &v)); q(start); q(v); pp(p, buf); nl(); }
    start = p; v = buf; pd(getsubopt(&p, keys, &v)); q(start); q(v); pp(p, buf); nl();
}
int main(void) {
    static char *const keys[] = {"ro", "rw", "size", NULL}, *const more[] = {"", "a", "a", NULL};
    static char *const none[] = {NULL};
    static char one[] = "rw,size=10,bogus,ro=,x=1=2,size", two[] = "siz,sizes,=v,,ro,", three[] = "=v,,a";
    static char four[] = "ro";

    run(one, keys); run(two, keys); run(three, more); run(four, none);
    return 0;
}
