// `exit` flushes and closes every stream, from below `main` or by returning from it (C99 §7.20.4.3,
// §5.1.2.2.3).
#include "test.h"
#include "files_prelude.h"
int main(void) { FILE *f = fopen("f", "w"); fputs("returned", f); printf("out"); return 4; }
