/* hsearch: the entry of hcreate's table whose key is strcmp-equal to item.key; with ENTER, when
   there is none, item put in the first empty entry from the key's hash on, and that entry answered.
   NULL when FIND finds nothing, and with errno ENOMEM when ENTER finds the table full or no table
   (POSIX.1-2024 hsearch). An entry found is answered as it is, ENTER replacing nothing. The hash is
   h × 31 + each byte, modulo the table's size, and a collision takes the next entry, wrapping. */
#include <errno.h>
#include <string.h>
#include "__search.h"

ENTRY *hsearch(ENTRY item, ACTION action)
{
    const unsigned char *k = (const unsigned char *)item.key;
    size_t h = 0, n;
    ENTRY *e;

    while (*k)
        h = h * 31 + *k++;
    if (__mica_hsize) {
        e = __mica_htab + h % __mica_hsize;
        for (n = __mica_hsize; n; n--) {
            if (!e->key) {
                if (action == FIND)
                    return NULL;
                *e = item;
                return e;
            }
            if (!strcmp(e->key, item.key))
                return e;
            if (++e == __mica_htab + __mica_hsize)
                e = __mica_htab;
        }
    }
    if (action == ENTER)
        errno = ENOMEM;
    return NULL;
}
