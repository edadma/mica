// Every header of this item in one unit with the rest of the library's: nothing is declared twice in
// a way that conflicts, and `NULL` from `locale.h`, `stdlib.h` and `string.h` is one definition.
#include "test.h"
#include <signal.h>
#include <locale.h>
#include <stddef.h>
#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <locale.h>
int main(void) {
    pd(NULL == (void *)0); pd(sizeof(sig_atomic_t)); ps(setlocale(LC_ALL, NULL)); nl();
    return 0;
}
