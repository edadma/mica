// Append mode writes at the end whatever else wrote there: two streams appending to one file each
// land after the other's bytes (C99 §7.19.5.3p5).
#include "test.h"
#include "files_prelude.h"
int main(void) {
    FILE *f = fopen("f", "a"), *g;
    fputs("de", f); fclose(f);
    f = fopen("f", "a"); g = fopen("f", "a");
    fputs("1", f); fputs("2", g);
    fflush(g); fflush(f);
    fclose(f); fclose(g);
    show("f"); nl();
    return 0;
}
