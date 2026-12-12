/* POSIX.1-2024's sys/uio.h (docs/libc.md § Descriptors): struct iovec, and readv and writev, which
   read into and write from a list of buffers. */
#ifndef _SYS_UIO_H
#define _SYS_UIO_H

#ifndef __YALIBC_SIZE_T
#define __YALIBC_SIZE_T
typedef @SIZE_TYPE@ size_t;
#endif

/* POSIX's signed size, as unistd.h has it. */
#ifndef __YALIBC_SSIZE_T
#define __YALIBC_SSIZE_T
typedef @PTRDIFF_TYPE@ ssize_t;
#endif

/* One buffer of a list: where it starts and its bytes; sys/socket.h's too, under the same guard. */
#ifndef __YALIBC_IOVEC
#define __YALIBC_IOVEC
struct iovec {
    void *iov_base;
    size_t iov_len;
};
#endif

ssize_t readv(int fildes, const struct iovec *iov, int iovcnt);
ssize_t writev(int fildes, const struct iovec *iov, int iovcnt);

#endif
