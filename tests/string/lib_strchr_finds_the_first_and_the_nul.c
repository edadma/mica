#include "test.h"
int main(void) {
    const char *s = "hello", *e = "";
    pp(strchr(s, 'l'), s); pp(strchr(s, 'h'), s); pp(strchr(s, 'o'), s);
    pp(strchr(s, 'z'), s); pp(strchr(s, '\0'), s); pp(strchr(e, '\0'), e); pp(strchr(e, 'a'), e);
    nl();
    return 0;
}
