// perror of the numbers errno.h gained, on stderr: a non-empty prefix, an empty one and a null one,
// for EPIPE (32), ECONNREFUSED (111) and ENOTRECOVERABLE (131). Nothing on stdout but the marker.
#include "test.h"
#include <errno.h>
#include <stdio.h>
int main(void) {
    printf("out\n");
    errno = EPIPE; perror("write");
    errno = ECONNREFUSED; perror("");
    errno = ENOTRECOVERABLE; perror(NULL);
    errno = 132; perror("x");
    return 0;
}
