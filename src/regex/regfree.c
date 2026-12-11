/* regfree: frees what regcomp allocated for preg (POSIX.1-2024 regfree), leaving errno as it was. */
#include <regex.h>
#include <stdlib.h>
#include "__regex.h"

void regfree(regex_t *preg)
{
    struct __yalibc_re *re = preg->__re_prog;

    if (re) {
        free(re->code);
        free(re->map);
        free(re->dir);
        free(re->order);
        free(re);
        preg->__re_prog = NULL;
    }
}
