/* getopt: the next option character of argv[optind], options grouped in one element read one by one
   (POSIX.1-2024 getopt, XBD 12.2's guidelines 3 to 7, 9 and 10). -1, optind unchanged, at a null
   element, one not starting '-', or "-" alone; -1 past "--", optind counting it. An option followed
   by ':' in optstring takes the rest of its element, or the next element whole, optind then moving 2
   — when that passes argc the argument is missing. A character not in optstring, or ':', answers
   '?'; a missing argument answers ':' when optstring begins with ':' (after an optional '+') and '?'
   otherwise; either way optopt is the option. Unless optstring begins with ':' or opterr is 0, an
   error writes "<argv[0]>: illegal option -- c" or "<argv[0]>: option requires an argument -- c" and
   a newline on stderr. Where it is within an element is kept apart from optind and starts over when
   optind is not the element it was in, so setting optind to 1 rescans from the start. */
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int at;       /* the element of argv the next character is in */
static int next = 1; /* the index of that character in it */

static int fail(char *const argv[], const char *why, int c, int quiet, int r)
{
    optopt = c;
    if (opterr && !quiet) {
        fputs(argv[0] ? argv[0] : "", stderr);
        fputs(why, stderr);
        putc(c, stderr);
        putc('\n', stderr);
    }
    return r;
}

int getopt(int argc, char *const argv[], const char *optstring)
{
    const char *a, *o;
    int c, quiet;

    if (*optstring == '+')
        optstring++;
    quiet = *optstring == ':';
    if (at != optind) {
        at = optind;
        next = 1;
    }
    if (next == 1) {
        if (optind >= argc || !(a = argv[optind]) || a[0] != '-' || !a[1])
            return -1;
        if (a[1] == '-' && !a[2]) {
            at = ++optind;
            return -1;
        }
    }
    a = argv[optind];
    c = (unsigned char)a[next++];
    if (!a[next]) {
        at = ++optind;
        next = 1;
    }
    if (c == ':' || !(o = strchr(optstring, c)))
        return fail(argv, ": illegal option -- ", c, quiet, '?');
    if (o[1] != ':')
        return c;
    if (next != 1) {
        optarg = (char *)a + next;
        at = ++optind;
        next = 1;
        return c;
    }
    optarg = argv[optind];
    at = optind += 1;
    if (optind > argc)
        return fail(argv, ": option requires an argument -- ", c, quiet, quiet ? ':' : '?');
    return c;
}
