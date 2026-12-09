// Many variables: each is found after others are added and taken out, from the first to the last,
// and the environment empties and fills again.
#include "test.h"
#include "posix_prelude.h"
int main(void) {
    static const char *names[] = { "A", "BB", "CCC", "D", "E" };
    int i;
    for (i = 0; i < 5; i++) setenv(names[i], names[(i + 1) % 5], 1);
    unsetenv("CCC"); unsetenv("A");
    for (i = 0; i < 5; i++) pt(getenv(names[i]));
    unsetenv("E"); setenv("A", "again", 0); unsetenv("BB"); unsetenv("D");
    for (i = 0; i < 5; i++) pt(getenv(names[i]));
    unsetenv("A"); pt(getenv("A")); setenv("F", "1", 0); pt(getenv("F")); nl();
    return 0;
}
