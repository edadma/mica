/* __yalibc_pathconf: the value of a pathname variable by its _PC_ name, which pathconf and fpathconf
   share (POSIX.1-2024 fpathconf, docs/libc.md § Configuration). Every file has the same values:
   limits.h's for a limit, unistd.h's for an option that holds for every file, -1 for one that holds
   for none and for the transfer sizes and allocation granule, which nothing here bounds. Answers -2
   for a name of no variable, a value no variable has. */
#include <unistd.h>
#include <limits.h>

/* The answer for name n is values[n - 1]. */
static const long values[_PC_VDISABLE] = {
    [_PC_2_SYMLINKS - 1] = _POSIX2_SYMLINKS,
    [_PC_ALLOC_SIZE_MIN - 1] = -1,
    [_PC_ASYNC_IO - 1] = _POSIX_ASYNC_IO,
    [_PC_CHOWN_RESTRICTED - 1] = _POSIX_CHOWN_RESTRICTED,
    [_PC_FALLOC - 1] = _POSIX_FALLOC,
    [_PC_FILESIZEBITS - 1] = FILESIZEBITS,
    [_PC_LINK_MAX - 1] = LINK_MAX,
    [_PC_MAX_CANON - 1] = MAX_CANON,
    [_PC_MAX_INPUT - 1] = MAX_INPUT,
    [_PC_NAME_MAX - 1] = NAME_MAX,
    [_PC_NO_TRUNC - 1] = _POSIX_NO_TRUNC,
    [_PC_PATH_MAX - 1] = PATH_MAX,
    [_PC_PIPE_BUF - 1] = PIPE_BUF,
    [_PC_PRIO_IO - 1] = _POSIX_PRIO_IO,
    [_PC_REC_INCR_XFER_SIZE - 1] = -1,
    [_PC_REC_MAX_XFER_SIZE - 1] = -1,
    [_PC_REC_MIN_XFER_SIZE - 1] = -1,
    [_PC_REC_XFER_ALIGN - 1] = -1,
    [_PC_SYMLINK_MAX - 1] = SYMLINK_MAX,
    [_PC_SYNC_IO - 1] = _POSIX_SYNC_IO,
    [_PC_TEXTDOMAIN_MAX - 1] = TEXTDOMAIN_MAX,
    [_PC_TIMESTAMP_RESOLUTION - 1] = _POSIX_TIMESTAMP_RESOLUTION,
    [_PC_VDISABLE - 1] = _POSIX_VDISABLE,
};

long __yalibc_pathconf(int name)
{
    if (name < 1 || name > _PC_VDISABLE) return -2;
    return values[name - 1];
}
