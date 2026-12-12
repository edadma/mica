/* What the descriptor functions share (docs/libc.md § Descriptors). */
#ifndef __YALIBC_FD_H
#define __YALIBC_FD_H

/* Whether fd is open: 0 with errno as it was, or -1 with errno EBADF. Asked of the _isatty stub,
   which says EBADF of a descriptor that is not open and of no other. */
int __yalibc_fd_open(int fd);

/* The file mode creation mask, umask's: the permission bits open and creat take off the mode of a
   file they create. */
extern unsigned int __yalibc_umask;

#endif
