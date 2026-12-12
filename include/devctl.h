/* POSIX.1-2024's devctl.h (README.md § Memory, IPC and asynchronous I/O): device control, an
   option yalibc does not support (_POSIX_DEVICE_CONTROL is 0). posix_devctl answers ENOSYS, as its
   return value: no device takes a command. */
#ifndef _DEVCTL_H
#define _DEVCTL_H

#include <sys/types.h>

int posix_devctl(int fildes, int dcmd, void *restrict dev_data_ptr, size_t nbyte, int *restrict dev_info_ptr);

#endif
