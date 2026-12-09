// The constants of `stdio.h`: BUFSIZ is C99's least (§7.19.2), FOPEN_MAX the descriptors, and
// FILENAME_MAX the longest path and its NUL.
#include "test.h"
#include "files_prelude.h"
int main(void) { pd(BUFSIZ); pd(FOPEN_MAX); pd(FILENAME_MAX); pd(EOF); pd(_IOFBF); pd(_IOLBF); pd(_IONBF); pd(SEEK_SET); pd(SEEK_CUR); pd(SEEK_END); pd(stdin != stdout); return 0; }
