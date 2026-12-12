/* __yalibc_bind: the list of text domains with a directory or a codeset bound, which bindtextdomain
   and bind_textdomain_codeset keep (src/internal/__libintl.h). */
#include <stdlib.h>
#include <string.h>
#include "__libintl.h"

static struct __yalibc_binding *bindings;

char *__yalibc_bind(const char *domainname, const char *name, int which)
{
    struct __yalibc_binding *b;
    char *copy;

    if (!domainname || !*domainname)
        return NULL;
    for (b = bindings; b; b = b->next)
        if (!strcmp(b->domain, domainname))
            break;
    if (!name)
        return b ? b->names[which] : NULL;
    copy = strdup(name);
    if (!copy)
        return NULL;
    if (!b) {
        b = malloc(sizeof *b);
        if (b)
            b->domain = strdup(domainname);
        if (!b || !b->domain) {
            free(b);
            free(copy);
            return NULL;
        }
        b->names[0] = b->names[1] = NULL;
        b->next = bindings;
        bindings = b;
    }
    free(b->names[which]);
    b->names[which] = copy;
    return copy;
}
