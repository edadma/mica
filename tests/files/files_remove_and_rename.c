// `remove` deletes a name and `rename` moves one, replacing what the new name held; each answers
// nonzero with ENOENT for a missing name.
#include "test.h"
#include "files_prelude.h"
int main(void) {
    pd(rename("a", "b")); errno = 0; pd(fopen("a", "r") == NULL); pd(errno == ENOENT);
    show("b"); nl();
    errno = 0; pd(rename("missing", "c") != 0); pd(errno == ENOENT);
    pd(rename("d", "e")); show("e"); nl();
    pd(remove("b")); errno = 0; pd(remove("b") != 0); pd(errno == ENOENT); nl();
    return 0;
}
