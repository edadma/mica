// There are no message catalogs: `catopen` answers (nl_catd)-1 with ENOSYS (38) for either oflag,
// `catgets` answers the default string it was given with EBADF (9) whatever the descriptor, and
// `catclose` answers -1 with EBADF (POSIX.1-2024 catopen, catgets, catclose).
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <nl_types.h>
int main(void) {
    const char *s = "default";
    nl_item item = NL_SETD;
    errno = 0; pd(catopen("cat", 0) == (nl_catd)-1); pd(errno);
    errno = 0; pd(catopen("cat", NL_CAT_LOCALE) == (nl_catd)-1); pd(errno); nl();
    errno = 0; pd(catgets((nl_catd)-1, NL_SETD, 1, s) == s); pd(errno);
    errno = 0; pd(catgets((nl_catd)0, item, 2, s) == s); pd(errno); nl();
    errno = 0; pd(catclose((nl_catd)-1)); pd(errno);
    errno = 0; pd(catclose((nl_catd)0)); pd(errno); nl();
    return 0;
}
