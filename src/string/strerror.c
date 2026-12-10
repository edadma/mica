/* strerror: the message of the error number n (C99 §7.21.6.2, docs/libc.md § Errors): one for each
   number of errno.h, in the host C library's words, and "Unknown error" for any other. */
#include <errno.h>
#include <string.h>

/* Each message after the byte of its number, the numbers ascending (every one below 255, the byte that
   ends the table); the last, after 255, answers every number not listed. */
static const char messages[] =
    "\001" "Operation not permitted\0"
    "\002" "No such file or directory\0"
    "\003" "No such process\0"
    "\004" "Interrupted system call\0"
    "\005" "Input/output error\0"
    "\006" "No such device or address\0"
    "\007" "Argument list too long\0"
    "\010" "Exec format error\0"
    "\011" "Bad file descriptor\0"
    "\012" "No child processes\0"
    "\013" "Resource temporarily unavailable\0"
    "\014" "Cannot allocate memory\0"
    "\015" "Permission denied\0"
    "\016" "Bad address\0"
    "\020" "Device or resource busy\0"
    "\021" "File exists\0"
    "\022" "Invalid cross-device link\0"
    "\023" "No such device\0"
    "\024" "Not a directory\0"
    "\025" "Is a directory\0"
    "\026" "Invalid argument\0"
    "\027" "Too many open files in system\0"
    "\030" "Too many open files\0"
    "\031" "Inappropriate ioctl for device\0"
    "\032" "Text file busy\0"
    "\033" "File too large\0"
    "\034" "No space left on device\0"
    "\035" "Illegal seek\0"
    "\036" "Read-only file system\0"
    "\037" "Too many links\0"
    "\040" "Broken pipe\0"
    "\041" "Numerical argument out of domain\0"
    "\042" "Result too large\0"
    "\043" "Resource deadlock avoided\0"
    "\044" "File name too long\0"
    "\045" "No locks available\0"
    "\046" "Function not implemented\0"
    "\047" "Directory not empty\0"
    "\050" "Too many levels of symbolic links\0"
    "\052" "No message of desired type\0"
    "\053" "Identifier removed\0"
    "\103" "Link has been severed\0"
    "\107" "Protocol error\0"
    "\110" "Multihop attempted\0"
    "\112" "Bad message\0"
    "\113" "Value too large to be stored in data type\0"
    "\124" "Illegal byte sequence\0"
    "\130" "Socket operation on non-socket\0"
    "\131" "Destination address required\0"
    "\132" "Message too long\0"
    "\133" "Protocol wrong type for socket\0"
    "\134" "Protocol not available\0"
    "\135" "Protocol not supported\0"
    "\136" "Socket type not supported\0"
    "\137" "Operation not supported\0"
    "\141" "Address family not supported by protocol family\0"
    "\142" "Address already in use\0"
    "\143" "Cannot assign requested address\0"
    "\144" "Network is down\0"
    "\145" "Network is unreachable\0"
    "\146" "Network dropped connection on reset\0"
    "\147" "Software caused connection abort\0"
    "\150" "Connection reset by peer\0"
    "\151" "No buffer space available\0"
    "\152" "Transport endpoint is already connected\0"
    "\153" "Transport endpoint is not connected\0"
    "\156" "Connection timed out\0"
    "\157" "Connection refused\0"
    "\161" "No route to host\0"
    "\162" "Operation already in progress\0"
    "\163" "Operation now in progress\0"
    "\164" "Stale file handle\0"
    "\172" "Disk quota exceeded\0"
    "\175" "Operation canceled\0"
    "\202" "Owner died\0"
    "\203" "State not recoverable\0"
    "\377" "Unknown error";

char *strerror(int n)
{
    const unsigned char *p = (const unsigned char *)messages;

    while (*p != n && *p != 0xFF)
        while (*p++)
            ;
    return (char *)p + 1;
}
