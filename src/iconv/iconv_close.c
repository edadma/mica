/* iconv_close: lets the descriptor cd go, which holds nothing; answers 0, or -1 with errno EBADF for
   a cd iconv_open did not answer (POSIX.1-2024 iconv_close). */
#include <errno.h>
#include <iconv.h>
#include <stdint.h>
#include "__iconv.h"

int iconv_close(iconv_t cd)
{
    unsigned long v = (unsigned long)(uintptr_t)cd;

    if (!__YALIBC_ICONV_VALID(v)) {
        errno = EBADF;
        return -1;
    }
    return 0;
}
