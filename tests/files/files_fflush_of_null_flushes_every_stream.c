// `fflush(NULL)` writes every stream's waiting output, and leaves a stream that is reading as it was.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *a = fopen("a", "w"), *b = fopen("b", "w"), *r;
    char s[8];
    fputs("one", a); fputs("two", b);
    r = fopen("a", "r"); pd(fgets(s, 8, r) == NULL); fclose(r);
    pd(fflush(NULL));
    r = fopen("a", "r"); ps(fgets(s, 8, r)); pd(fgetc(r)); fclose(r);
    r = fopen("b", "r"); pd(fgetc(r)); pd(fflush(NULL)); pd(fgetc(r)); fclose(r); nl();
    fclose(a); fclose(b);
    return 0;
}
