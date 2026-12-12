/* __yalibc_cmsg_nxthdr: CMSG_NXTHDR (POSIX.1-2024 sys/socket.h, docs/libc.md § Sockets). The
   ancillary data object after cmsg in mhdr's control buffer, each starting at a multiple of size_t's
   size from the buffer's start; a null pointer where fewer bytes than a header are left after cmsg,
   or where cmsg's own length is less than a header's (it would lead nowhere); the first object, as
   CMSG_FIRSTHDR gives it, for a null cmsg. */
#include <stddef.h>
#include <sys/socket.h>

struct cmsghdr *__yalibc_cmsg_nxthdr(const struct msghdr *mhdr, const struct cmsghdr *cmsg)
{
    size_t step, left;

    if (cmsg == NULL)
        return CMSG_FIRSTHDR(mhdr);
    if (cmsg->cmsg_len < sizeof(struct cmsghdr))
        return NULL;
    step = __YALIBC_CMSG_ALIGN(cmsg->cmsg_len);
    left = (size_t)((const unsigned char *)mhdr->msg_control + mhdr->msg_controllen
                    - (const unsigned char *)cmsg);
    if (step > left || left - step < sizeof(struct cmsghdr))
        return NULL;
    return (struct cmsghdr *)((unsigned char *)cmsg + step);
}
