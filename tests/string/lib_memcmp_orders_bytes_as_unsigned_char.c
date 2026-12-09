#include "test.h"
int main(void) {
    sg(memcmp("\x80", "\x01", 1)); sg(memcmp("\x01", "\x80", 1));
    sg(memcmp("\xFF", "\xFE", 1)); sg(memcmp("a", "\xE9", 1));
    nl();
    return 0;
}
