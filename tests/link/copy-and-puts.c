/* A program that copies bytes and writes a line calls nothing of any other family, and links none of
   one: copy-and-puts.links names the families. */
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[8];

    memcpy(line, "copied", 7);
    puts(line);
    return 0;
}
