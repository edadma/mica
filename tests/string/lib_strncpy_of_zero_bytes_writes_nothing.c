#include "test.h"
int main(void) {
    char b[3] = { 'p', 'q', 'r' };
    pp(strncpy(b, "abc", 0), b); pm(b, 3);
    return 0;
}
