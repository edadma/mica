/* POSIX.1-2024's sys/utsname.h (README.md § Porting): the names of the system the
   program runs on, each a string in 16 bytes. */
#ifndef _SYS_UTSNAME_H
#define _SYS_UTSNAME_H

struct utsname {
    char sysname[16];
    char nodename[16];
    char release[16];
    char version[16];
    char machine[16];
};

int uname(struct utsname *name);

#endif
