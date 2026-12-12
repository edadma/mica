/* posix_devctl: a command to the device fildes is open on (POSIX.1-2024). No device takes one: it
   answers ENOSYS, as the return value, and writes nothing through dev_data_ptr or dev_info_ptr
   (README.md § Porting: a port with device control replaces it). */
#include <devctl.h>
#include <errno.h>

int posix_devctl(int fildes, int dcmd, void *restrict dev_data_ptr, size_t nbyte, int *restrict dev_info_ptr)
{
    (void)fildes;
    (void)dcmd;
    (void)dev_data_ptr;
    (void)nbyte;
    (void)dev_info_ptr;
    return ENOSYS;
}
