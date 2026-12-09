// `fgets` stops after a newline or n - 1 bytes; the last line, with no newline, ends at the end of
// the file; then NULL with the array untouched. n = 1 reads nothing and stores the NUL.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    char s[8];
    FILE *f = fopen("f", "r");
    ps(fgets(s, 5, f)); ps("|"); ps(fgets(s, 5, f)); ps("|"); ps(fgets(s, 5, f)); ps("|");
    ps(fgets(s, 5, f)); ps("|");
    memcpy(s, "keep", 5);
    pd(fgets(s, 5, f) == NULL); ps(s); pd(feof(f) != 0); nl();
    fclose(f);
    f = fopen("f", "r");
    s[0] = 'z';
    pd(fgets(s, 1, f) == s); pd(s[0]); pd(fgetc(f));
    pd(fgets(s, 2, f) == s); ps(s); nl();
    fclose(f);
    return 0;
}
