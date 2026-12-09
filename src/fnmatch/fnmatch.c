/* fnmatch: 0 when string matches the shell pattern, FNM_NOMATCH when it does not (POSIX.1-2024
   fnmatch, XCU 2.14). '?' is any one character, '*' any run of them, a bracket expression one
   character of its set — ranges by byte value, '!' first negating it, ']' first or '-' first or last
   standing for itself, the classes [:alpha:] and the rest of ctype.h's twelve, and [.c.] and [=c=]
   the one character c, the "C" locale having no other collating elements — and '\' makes the
   character after it ordinary, in brackets too. Without FNM_NOESCAPE a trailing '\' is itself; with
   it '\' is ordinary. A '[' with no ']' to close it is itself. FNM_PATHNAME: a '/' of string is
   matched by a '/' of pattern alone. FNM_PERIOD: a '.' at string's start, or with FNM_PATHNAME
   after a '/', is matched by a '.' of pattern alone. FNM_CASEFOLD: letters match either case, in
   ranges and classes too. A '*' takes the shortest run that lets the rest match, one character more
   at each failure. */
#include <ctype.h>
#include <fnmatch.h>
#include <string.h>

static const char names[] = "alnum\0alpha\0blank\0cntrl\0digit\0graph\0lower\0print\0punct\0space\0upper\0xdigit";

static int (*const tests[12])(int) = { isalnum, isalpha, isblank, iscntrl, isdigit, isgraph,
                                       islower, isprint, ispunct, isspace, isupper, isxdigit };

/* c in the other case, or c itself when it is not a letter. */
static int other(int c)
{
    return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c >= 'a' && c <= 'z' ? c - ('a' - 'A') : c;
}

/* One character of a bracket expression at *pp, *pp moved past it: escaped, a collating symbol or
   equivalence class of one character, or the character itself; -1 for a symbol of more characters,
   which no character is. */
static int elem(const char **pp, int flags)
{
    const char *p = *pp;
    int c = (unsigned char)*p++;

    if (c == '\\' && !(flags & FNM_NOESCAPE) && *p)
        c = (unsigned char)*p++;
    else if (c == '[' && (*p == '.' || *p == '=') && p[1] && p[2] == *p && p[3] == ']') {
        c = (unsigned char)p[1];
        p += 4;
    } else if (c == '[' && (*p == '.' || *p == '=')) {
        const char *e = strstr(p + 1, *p == '.' ? ".]" : "=]");

        if (e) {
            c = -1;
            p = e + 2;
        }
    }
    *pp = p;
    return c;
}

/* The bracket expression at p, just past its '[': answers the pattern after its ']' and sets *hit to
   whether c is in its set; NULL when no ']' closes it. */
static const char *bracket(const char *p, int c, int flags, int *hit)
{
    int neg = 0, in = 0, lo, hi, i, k;
    const char *start;

    if (*p == '!') {
        neg = 1;
        p++;
    }
    for (start = p; *p != ']' || p == start; ) {
        if (!*p)
            return NULL;
        if (p[0] == '[' && p[1] == ':') {
            const char *e = strstr(p + 2, ":]"), *n = names;

            if (!e)
                return NULL;
            for (i = 0; i < 12; i++, n += k + 1) {
                k = (int)strlen(n);
                if (e - (p + 2) == k && !memcmp(p + 2, n, (size_t)k))
                    in |= tests[i](c) || ((flags & FNM_CASEFOLD) && tests[i](other(c)));
            }
            p = e + 2;
            continue;
        }
        lo = hi = elem(&p, flags);
        if (*p == '-' && p[1] && p[1] != ']') {
            p++;
            hi = elem(&p, flags);
        }
        if (lo >= 0 && hi >= 0)
            in |= (lo <= c && c <= hi) || ((flags & FNM_CASEFOLD) && lo <= other(c) && other(c) <= hi);
    }
    *hit = in ^ neg;
    return p + 1;
}

int fnmatch(const char *pattern, const char *string, int flags)
{
    const char *p = pattern, *s = string, *star = NULL, *from = NULL, *q;
    int c, hit, lead, path = flags & FNM_PATHNAME;

    for (;;) {
        c = (unsigned char)*p;
        lead = (flags & FNM_PERIOD) && *s == '.' && (s == string || (path && s[-1] == '/'));
        if (c == '*') {
            while (*p == '*')
                p++;
            if (lead)
                goto fail;
            star = p;
            from = s;
            continue;
        }
        if (!*s) {
            if (!c)
                return 0;
            goto fail;
        }
        if (!c)
            goto fail;
        if (c == '?' || (c == '[' && (q = bracket(p + 1, (unsigned char)*s, flags, &hit)) != NULL)) {
            if (lead || (path && *s == '/') || (c == '[' && !hit))
                goto fail;
            p = c == '?' ? p + 1 : q;
            s++;
            continue;
        }
        if (c == '\\' && !(flags & FNM_NOESCAPE) && p[1])
            c = (unsigned char)*++p;
        if (c != (unsigned char)*s && !((flags & FNM_CASEFOLD) && other(c) == (unsigned char)*s))
            goto fail;
        p++;
        s++;
        continue;
    fail:
        if (!star || !*from || (path && *from == '/'))
            return FNM_NOMATCH;
        p = star;
        s = ++from;
    }
}
