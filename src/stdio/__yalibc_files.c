/* __yalibc_files: the table of streams (docs/libc.md § Buffering). stdin and stdout have static buffers
   of __YALIBC_BUF bytes and stderr is unbuffered; stdout's buffering is decided at its first write. The
   other slots are free until fopen takes one. */
#include "__stdio.h"

static unsigned char in_buf[__YALIBC_BUF];
static unsigned char out_buf[__YALIBC_BUF];
static unsigned char err_buf[1];

FILE __yalibc_files[FOPEN_MAX] = {
    { in_buf, __YALIBC_BUF, 0, 0, 0, __YALIBC_R },
    { out_buf, __YALIBC_BUF, 0, 0, 1, __YALIBC_W | __YALIBC_PROBE },
    { err_buf, 1, 0, 0, 2, __YALIBC_W | __YALIBC_NBF },
};
