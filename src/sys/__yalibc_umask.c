/* The file mode creation mask (POSIX.1-2024 umask, docs/libc.md § Descriptors): no bit at first, so a
   file is born with the mode open was given until the program calls umask. */
#include "__fd.h"

unsigned int __yalibc_umask;
