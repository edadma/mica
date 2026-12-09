// A first call with a null pointer, before any string, gives NULL rather than reading through one.
#include "test.h"
int main(void) {
    pp(strtok(NULL, ","), "");
    nl();
    return 0;
}
