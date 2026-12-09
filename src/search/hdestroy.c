/* hdestroy: hcreate's table given back to free, the keys and data it pointed to untouched, so that
   hcreate may make another (POSIX.1-2024 hdestroy). */
#include <stdlib.h>
#include "__search.h"

void hdestroy(void)
{
    free(__mica_htab);
    __mica_htab = NULL;
    __mica_hsize = 0;
}
