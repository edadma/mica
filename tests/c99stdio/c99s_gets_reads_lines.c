// `gets` stores a line without its newline and a null character after it, an empty line as an empty
// string, a last line with no newline as it stands; at the end of the file, or when stdin cannot be
// read, it answers NULL with the array untouched (C99 §7.19.7.7). The program is read as C17, whose
// stdio.h declares no gets (C11 removed it), so it declares the member itself, as C99's did.
#include "test.h"
char *gets(char *s);
static void show(const char *s, int n) { int i; for (i = 0; i < n; i++) putchar(s[i] ? s[i] : '.'); putchar(' '); }
int main(void) {
    char s[16];
    memset(s, '#', 16);
    pd(gets(s) == s); show(s, 7); pd(gets(s) == s); show(s, 2); pd(gets(s) == s); show(s, 7); nl();
    strcpy(s, "keep"); pd(gets(s) == NULL); ps(s); pd(feof(stdin) != 0);
    clearerr(stdin); fclose(stdin); pd(gets(s) == NULL); ps(s); nl();
    return 0;
}
