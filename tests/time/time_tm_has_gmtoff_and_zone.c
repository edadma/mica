// struct tm has POSIX.1-2024's tm_gmtoff, a long, and tm_zone, a const char *. The one zone is UTC,
// so every function that fills a structure sets them to 0 and to "UTC", tzname[0]'s text, whatever
// they held: gmtime, localtime, their _r forms, mktime and timegm (which do not read them: the time
// answered is the same), strptime's %Z and %s. A strptime that reads no zone leaves them alone, and
// strftime's %z and %Z agree with them.
#include <time.h>
#include <string.h>
#include "test.h"
static void set(struct tm *t) { t->tm_gmtoff = 77; t->tm_zone = "X"; }
static void z(const struct tm *t) { pd(t->tm_gmtoff == 0); ps(t->tm_zone); putchar('.'); nl(); }
int main(void) {
    time_t t = 86400;
    struct tm a, *p;
    long *off = &a.tm_gmtoff;
    const char **zone = &a.tm_zone;
    char buf[16];
    p = gmtime(&t); z(p);
    set(p);
    p = localtime(&t); z(p);
    set(&a); gmtime_r(&t, &a); z(&a);
    set(&a); localtime_r(&t, &a); z(&a);
    set(&a); pd(mktime(&a) == t); z(&a);
    set(&a); pd(timegm(&a) == t); z(&a);
    set(&a); pd(strptime("UTC", "%Z", &a) != 0); z(&a);
    set(&a); pd(strptime("86400", "%s", &a) != 0); z(&a);
    set(&a); pd(strptime("12", "%H", &a) != 0); pd(a.tm_gmtoff == 77); ps(a.tm_zone); putchar('.'); nl();
    gmtime_r(&t, &a);
    pd((int)strftime(buf, sizeof buf, "%z %Z", &a)); ps(buf); putchar('.'); nl();
    pd(*off == 0); pd(strcmp(*zone, tzname[0]) == 0); putchar('.'); nl();
    return 0;
}
