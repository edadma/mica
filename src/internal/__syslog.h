/* What syslog.h's members share: openlog's settings and setlogmask's mask. */
#ifndef __YALIBC_SYSLOG_H
#define __YALIBC_SYSLOG_H

/* `ident` is openlog's string itself, a null pointer before any; `option` and `facility` are its
   other arguments, 0 and LOG_USER before any; `mask` is setlogmask's, every priority at the start. */
struct __yalibc_log {
    const char *ident;
    int option;
    int facility;
    int mask;
};

extern struct __yalibc_log __yalibc_log;

#endif
