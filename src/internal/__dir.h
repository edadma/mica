/* A directory stream as dirent.h's functions keep it: the descriptor, the entries posix_getdents last
   wrote and how far readdir has read them, how many entries have been read since the start (telldir's
   answer) and the entry readdir answers. The buffer holds any one entry: the longest name is NAME_MAX
   characters. */
#ifndef __YALIBC_DIR_H
#define __YALIBC_DIR_H

#include <dirent.h>

#define __YALIBC_DIR_BUF 288

struct __yalibc_dir {
    int fd;
    unsigned pos, end;
    long loc;
    union {
        ino_t align;
        char bytes[__YALIBC_DIR_BUF];
    } buf;
    struct dirent ent;
};

#endif
