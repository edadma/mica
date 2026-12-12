// utmpx.h (POSIX.1-2024 getutxent, getutxid, getutxline, pututxline, setutxent, endutxent;
// docs/libc.md § Databases and loading), over a user accounting database of no entry. The three
// readers answer a null pointer with errno as it was (7) — before setutxent, after it, after
// endutxent, and for an id of each kind of type; pututxline answers a null pointer with ENOSYS, set
// afresh, and leaves its entry as given. Then struct utmpx's members as POSIX names them: the three
// arrays of char, ut_pid a pid_t, ut_type a short, ut_tv a struct timeval of a time_t and a
// suseconds_t; and the eight types of entry, all different, EMPTY 0.
#include <utmpx.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
static struct utmpx u;
static void readers(const char *when) {
    errno = 7;
    printf("%s %d %d %d %d\n", when, getutxent() == NULL, getutxid(&u) == NULL, getutxline(&u) == NULL, errno);
}
int main(void) {
    static const short types[] = {EMPTY, BOOT_TIME, OLD_TIME, NEW_TIME, USER_PROCESS, INIT_PROCESS, LOGIN_PROCESS,
                                  DEAD_PROCESS};
    int i, j, same = 0;
    pid_t *pid = &u.ut_pid;
    short *type = &u.ut_type;
    struct timeval *tv = &u.ut_tv;
    time_t *sec = &tv->tv_sec;
    suseconds_t *usec = &tv->tv_usec;

    strcpy(u.ut_user, "root"); memcpy(u.ut_id, "c1", 3); strcpy(u.ut_line, "console");
    *pid = 1; *sec = 5; *usec = 999999;
    readers("start");
    setutxent();
    readers("set");
    for (i = 0; i < 8; i++) {
        *type = types[i];
        errno = 7;
        if (getutxid(&u) != NULL || getutxline(&u) != NULL || errno != 7) printf("type %d found\n", types[i]);
    }
    endutxent();
    readers("end");
    *type = USER_PROCESS;
    errno = 0;
    i = pututxline(&u) == NULL;
    printf("put %d %d\n", i, errno == ENOSYS);
    errno = 0;
    i = pututxline(&u) == NULL;
    printf("put-again %d %d\n", i, errno == ENOSYS);
    readers("after-put");
    printf("entry %s %s %s %d %d %d %ld\n", u.ut_user, u.ut_id, u.ut_line, (int)u.ut_pid, u.ut_type == USER_PROCESS,
           (int)u.ut_tv.tv_sec, (long)u.ut_tv.tv_usec);
    printf("arrays %d %d %d\n", sizeof u.ut_user > 8, sizeof u.ut_id > 1, sizeof u.ut_line > 8);
    for (i = 0; i < 8; i++)
        for (j = i + 1; j < 8; j++)
            if (types[i] == types[j]) same++;
    printf("types %d %d\n", same, EMPTY);
    return 0;
}
