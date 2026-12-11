/* __mica_tss: the table of thread-specific storage that the tss_ functions share (docs/libc.md
   § Threads): for each of the __MICA_TSS_KEYS keys its value and its destructor, and in used a bit for
   each key that exists, bit k for key k. A key's value is null while it does not exist. */
#include "__tss.h"

struct __mica_tss_table __mica_tss;
