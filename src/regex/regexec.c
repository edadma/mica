/* regexec: the leftmost match of a program regcomp compiled (__regex.h), the best of those starting
   there by the comparison regcomp's key list makes (POSIX.1-2024 XBD 9.1 and regexec: the longest,
   each subexpression the leftmost-longest the ones before it allow, a repeated one's iterations each
   the longest from left to right, a minimal repetition the shortest).

   A program without a back-reference runs on the state machine (__yalibc_re_vm.c), in time linear in the
   string's length; one with a back-reference on the backtracker (__yalibc_re_bt.c), which can take time
   exponential in it and gives up past a bound. A program too big for the state machine's tables goes to
   the backtracker too. Both answer the same for any program the state machine can run. With REG_NOSUB,
   or nmatch 0, any match is enough. A string longer than regoff_t can hold an offset into is
   REG_ESPACE. */
#include <ctype.h>
#include <regex.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "__regex.h"

int __yalibc_re_one(const unsigned char *a, int ch, int cflags)
{
    if (*a == R_CHAR)
        return ((cflags & REG_ICASE) ? tolower(ch) : ch) == a[1];
    if (*a == R_ANY)
        return !(ch == '\n' && (cflags & REG_NEWLINE));
    return a[1 + (ch >> 3)] >> (ch & 7) & 1;
}

int __yalibc_re_cmp(const struct __yalibc_re *re, const regoff_t *x, const regoff_t *y, unsigned from, unsigned to,
                  int (*hc)(void *, unsigned, const regoff_t *, const regoff_t *), void *ctx)
{
    unsigned i, k;
    int d = 0;
    regoff_t xs, ys, xe, ye;

    for (i = from; i < to && !d; i++) {
        k = (unsigned)(re->order[i] >> 2) * 2;
        xs = x[k];
        ys = y[k];
        if ((xs < 0) != (ys < 0))
            return ys < 0 ? 1 : -1;
        if (xs < 0)
            continue;
        xe = x[k + 1];
        ye = y[k + 1];
        switch (re->order[i] & 3) {
        case K_START:
            d = (xs < ys) - (xs > ys);
            break;
        case K_END:
            d = (xe > ye) - (xe < ye);
            break;
        case K_SPAN:
            d = (xe - xs < ye - ys) - (xe - xs > ye - ys);
            break;
        default:
            k = re->hist[k / 2];
            d = hc ? hc(ctx, i, x, y) : (x[k] < y[k]) - (x[k] > y[k]);
        }
    }
    return d;
}

int regexec(const regex_t *restrict preg, const char *restrict string, size_t nmatch, regmatch_t pmatch[restrict],
            int eflags)
{
    const struct __yalibc_re *re = preg->__re_prog;
    unsigned w = 2u * re->nrec + 2 + 2u * re->nhist, i;
    int quick = (re->cflags & REG_NOSUB) || !nmatch, result;
    size_t n = strlen(string);
    regoff_t len = (regoff_t)n, *out;

    if (n > PTRDIFF_MAX || !(out = malloc(w * sizeof *out)))
        return REG_ESPACE;
    if (re->bref || (eflags & __YALIBC_REG_BACKTRACK))
        result = __yalibc_re_bt(re, (const unsigned char *)string, len, eflags, quick, out);
    else if ((result = __yalibc_re_vm(re, (const unsigned char *)string, len, eflags, quick, out)) == REG_ESPACE
             && !(eflags & __YALIBC_REG_VM))
        result = __yalibc_re_bt(re, (const unsigned char *)string, len, eflags, quick, out);
    if (!result && !quick) {
        pmatch[0].rm_so = out[2 * re->nrec];
        pmatch[0].rm_eo = out[2 * re->nrec + 1];
        for (i = 1; i < nmatch; i++)
            if (i <= preg->re_nsub) {
                pmatch[i].rm_so = out[2 * re->map[i]];
                pmatch[i].rm_eo = out[2 * re->map[i] + 1];
            } else
                pmatch[i].rm_so = pmatch[i].rm_eo = -1;
    }
    free(out);
    return result;
}
