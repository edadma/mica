/* The table of thread-specific storage, __mica_tss's, and thrd_exit's hook into it. */
#include <threads.h>

struct __mica_tss_table {
    void *values[__MICA_TSS_KEYS];
    tss_dtor_t dtors[__MICA_TSS_KEYS];
    unsigned char used;
};

extern struct __mica_tss_table __mica_tss;
extern void (*__mica_tss_hook)(void);
