#include "test.h"
int main(void) {
    sg(strncmp("x\x80", "x\x7F", 2)); sg(strncmp("\x01", "\xFF", 1)); sg(strncmp("\xE9", "e", 1));
    nl();
    return 0;
}
