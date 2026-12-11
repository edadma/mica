/* The table of thread-specific storage, __yalibc_tss's, and thrd_exit's hook into it. */
#include <threads.h>

struct __yalibc_tss_table {
    void *values[__YALIBC_TSS_KEYS];
    tss_dtor_t dtors[__YALIBC_TSS_KEYS];
    unsigned char used;
};

extern struct __yalibc_tss_table __yalibc_tss;
extern void (*__yalibc_tss_hook)(void);
