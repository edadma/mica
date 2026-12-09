// Lines of 126 to 129 bytes, read with room for 127, straddle the 128-byte buffer at every offset.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    char s[200];
    FILE *f = fopen("f", "r");
    while (fgets(s, 128, f)) { pd(strlen(s)); putchar(s[strlen(s) - 1] == '\n' ? 'n' : s[strlen(s) - 1]); nl(); }
    fclose(f);
    f = fopen("f", "r");
    while (fgets(s, 200, f)) pd(strlen(s));
    nl();
    return 0;
}
