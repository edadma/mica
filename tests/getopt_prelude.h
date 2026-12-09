#include <unistd.h>
static void run(int argc, char **argv, const char *opts) {
    int c;
    optind = 1;
    while ((c = getopt(argc, argv, opts)) != -1) {
        putchar(c);
        if (c == '?' || c == ':') { putchar('='); putchar(optopt); }
        if (c == 'o') { putchar('['); ps(optarg); putchar(']'); }
        putchar(' ');
    }
    putchar('|'); pd(optind);
}

