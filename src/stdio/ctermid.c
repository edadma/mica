/* ctermid: the path of the process's controlling terminal, in s (of L_ctermid bytes) or, s null, in
   a string of the library's (POSIX.1-2024 ctermid, docs/libc.md § Terminals). The process has no
   controlling terminal and no path names one, so the path cannot be determined and the string is
   empty, as POSIX asks then. */
#include <stdio.h>

char *ctermid(char *s)
{
    static char none[L_ctermid];

    if (!s)
        return none;
    *s = '\0';
    return s;
}
