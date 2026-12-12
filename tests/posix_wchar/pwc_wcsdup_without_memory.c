// With the heap taken, `wcsdup` answers a null pointer with ENOMEM (POSIX.1-2024 wcsdup).
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <wchar.h>
int main(void) {
    exhaust();
    errno = 0; pd(wcsdup(L"") == NULL); pd(errno == ENOMEM); nl();
    return 0;
}
