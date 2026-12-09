// `exit` flushes and closes every stream, from below `main` or by returning from it (C99 §7.20.4.3,
// §5.1.2.2.3).
#include "test.h"
#include "files_prelude.h"
static void deep(int n) { FILE *f; if (n) { deep(n - 1); return; } f = fopen("f", "w"); fputs("unflushed", f); printf("out"); exit(3); }
int main(void) { FILE *g = fopen("g", "a"); fputs("+more", g); deep(3); return 1; }
