// C11 removed gets (N1570 Foreword p6), so stdio.h declares no gets to a program read as C17: the
// program may give the name a meaning of its own, which a declaration of char *gets(char *) would
// make a conflict and refuse.
#include <stdio.h>
static int gets(int x) { return x + 1; }
int main(void) {
    printf("%d\n", gets(41));
    return 0;
}
