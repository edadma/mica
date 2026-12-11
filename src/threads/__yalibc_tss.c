/* __yalibc_tss: the table of thread-specific storage that the tss_ functions share (docs/libc.md
   § Threads): for each of the __YALIBC_TSS_KEYS keys its value and its destructor, and in used a bit for
   each key that exists, bit k for key k. A key's value is null while it does not exist. */
#include "__tss.h"

struct __yalibc_tss_table __yalibc_tss;
