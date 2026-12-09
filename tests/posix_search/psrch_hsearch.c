// ENTER puts a new key in and answers its entry; an entry found is answered as it stands, ENTER
// replacing nothing; keys compare by strcmp, not by pointer; FIND of a key not there answers NULL and
// leaves errno; a table of 3 holds exactly 3, ENTER of a fourth answering NULL with ENOMEM while FIND
// still finds the three; hcreate(0) makes room for one, and hcreate with a table already made answers
// 0 and keeps it; after hdestroy, with no table, FIND answers NULL and ENTER NULL with ENOMEM
// (POSIX.1-2024 hsearch, hcreate, hdestroy).
#include "test.h"
#include "posix_prelude.h"
#include <search.h>
static int val[4] = { 1, 2, 3, 4 };
static ENTRY e, *r;
static ENTRY *put(char *k, int i, ACTION a) { e.key = k; e.data = &val[i]; return hsearch(e, a); }
int main(void) {
    char k[] = "one";
    pd(hcreate(3) != 0); r = put("one", 0, ENTER); ps(r->key); pd(*(int *)r->data); put("two", 1, ENTER); put("three", 2, ENTER); nl();
    r = put("two", 3, FIND); pd(*(int *)r->data); r = put("three", 3, ENTER); pd(*(int *)r->data); r = put(k, 3, FIND); pd(*(int *)r->data); pd(r->key == k); nl();
    errno = 0; pd(put("four", 3, FIND) == NULL); pd(errno); pd(put("four", 3, ENTER) == NULL); pd(errno == ENOMEM); nl();
    pd(*(int *)put("one", 3, FIND)->data); pd(*(int *)put("two", 3, FIND)->data); pd(*(int *)put("three", 3, FIND)->data); nl();
    pd(hcreate(10)); pd(*(int *)put("one", 3, FIND)->data); hdestroy(); nl();
    pd(hcreate(0) != 0); pd(put("x", 0, ENTER) != NULL); errno = 0; pd(put("y", 1, ENTER) == NULL); pd(errno == ENOMEM); pd(put("x", 1, FIND) != NULL); hdestroy(); nl();
    errno = 0; pd(put("x", 0, FIND) == NULL); pd(errno); pd(put("x", 0, ENTER) == NULL); pd(errno == ENOMEM); nl();
    pd(hcreate(2) != 0); pd(put("x", 0, FIND) == NULL); pd(*(int *)put("x", 1, ENTER)->data); hdestroy(); nl();
    return 0;
}
