// With the heap taken, `bindtextdomain` and `bind_textdomain_codeset` answer a null pointer with
// ENOMEM and bind nothing: the directory asked for afterwards is the default one and the codeset none
// (POSIX.1-2024 bindtextdomain, bind_textdomain_codeset).
#include "test.h"
#include "text_prelude.h"
#include "posix_prelude.h"
#include <libintl.h>
int main(void) {
    exhaust();
    errno = 0; pd(bindtextdomain("app", "/opt") == NULL); pd(errno == ENOMEM);
    errno = 0; pd(bind_textdomain_codeset("app", "UTF-8") == NULL); pd(errno == ENOMEM); nl();
    ps(bindtextdomain("app", 0)); ps(" "); pd(bind_textdomain_codeset("app", 0) == NULL); nl();
    return 0;
}
