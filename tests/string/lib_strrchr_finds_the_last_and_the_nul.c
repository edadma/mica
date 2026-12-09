#include "test.h"
int main(void) {
    const char *s = "hello", *e = "";
    pp(strrchr(s, 'l'), s); pp(strrchr(s, 'h'), s); pp(strrchr(s, 'o'), s);
    pp(strrchr(s, 'z'), s); pp(strrchr(s, '\0'), s); pp(strrchr(e, '\0'), e); pp(strrchr(e, 'a'), e);
    nl();
    return 0;
}
