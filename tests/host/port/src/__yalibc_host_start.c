/* The program's entry on the host and the errno yalibc's errno.h names. The host's loader calls the
   entry as it would call main; a program linked with `-e ___yalibc_host_start` starts here, so that
   what main returns goes to yalibc's exit — which flushes yalibc's streams and runs its atexit
   functions — and not to the host C library's. The program starts with no environment, as yalibc's
   getenv has it; the host's is read only by the host services. */
#include <stdlib.h>

int __yalibc_host_errno;

int main(int argc, char **argv);

void __yalibc_host_start(int argc, char **argv)
{
    exit(main(argc, argv));
}
