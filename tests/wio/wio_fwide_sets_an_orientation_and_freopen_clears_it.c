// `fwide` of a positive mode makes a stream with no orientation wide and of a negative one byte; and
// `freopen` leaves the stream with none, whatever it had (C99 §7.19.5.4, §7.24.3.5).
#include "test.h"
#include "files_prelude.h"
#include <wchar.h>
int main(void) {
    FILE *f = fopen("a", "r");
    pd(fwide(f, 0)); pu(fgetwc(f)); pd(fwide(f, 0));
    pd(freopen("a", "r", f) == f); pd(fwide(f, 0)); pd(fgetc(f)); pd(fwide(f, 0));
    pd(freopen("a", "r", f) == f); pd(fwide(f, -1)); pd(fgetwc(f) == WEOF);
    pd(freopen("a", "r", f) == f); pd(fwide(f, 1)); pd(fgetc(f)); pu(fgetwc(f)); nl();
    return 0;
}
