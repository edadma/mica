/* hdestroy: hcreate's table given back to free, the keys and data it pointed to untouched, so that
   hcreate may make another (POSIX.1-2024 hdestroy). */
#include <stdlib.h>
#include "__search.h"

void hdestroy(void)
{
    free(__yalibc_htab);
    __yalibc_htab = NULL;
    __yalibc_hsize = 0;
}
