/* regexec: the leftmost match of a program regcomp compiled (__regex.h), by backtracking over an
   explicit stack, so the C stack holds a fixed frame however long the string or the pattern.

   From each starting position in turn, every way the program can match is tried; the first starting
   position with any wins (POSIX.1-2024 XBD 9.1), and of its matches the best is reported. Matches are
   compared, in this order: each minimal repetition's record, in pattern order, a shorter span the
   better; then the whole match, a longer the better; then every other record in pattern order, one
   that took part better than one that did not, then an earlier start, then a later end. So the whole
   match is the longest, and each subpattern, from left to right, the longest the ones before it
   allow, a null match counting as longer than none; a repeated subexpression reports its last
   iteration, and the subexpressions within it -1 when that iteration had no part of them. With
   REG_NOSUB, or nmatch 0, the first match found is enough.

   The stack holds three kinds of entry: a choice (where to go on from, and at what position), a slot's
   value to put back, and a run of one-byte matches that can give a byte back. It grows from 32 entries
   to __MICA_RE_STACK_MAX; past that, or without memory, regexec answers REG_ESPACE. */
#include <ctype.h>
#include <regex.h>
#include <stdlib.h>
#include <string.h>
#include "__regex.h"

enum { K_CHOICE, K_UNDO, K_RUN };

struct entry {
    unsigned char kind;
    unsigned short pc; /* a choice's or a run's instruction; an undo's slot */
    regoff_t a;        /* the position; an undo's value; a run's least position */
    regoff_t n;        /* a run's bytes it can still give back */
};

struct stack {
    struct entry *e;
    unsigned sp, cap;
};

static int push(struct stack *s, int kind, unsigned pc, regoff_t a, regoff_t n)
{
    struct entry *e;

    if (s->sp == s->cap) {
        if (s->cap == __MICA_RE_STACK_MAX
            || !(e = realloc(s->e, (s->cap ? s->cap * 2 : 32) * sizeof *e)))
            return 0;
        s->e = e;
        s->cap = s->cap ? s->cap * 2 : 32;
    }
    e = s->e + s->sp++;
    e->kind = (unsigned char)kind;
    e->pc = (unsigned short)pc;
    e->a = a;
    e->n = n;
    return 1;
}

static unsigned get16(const unsigned char *p)
{
    return p[0] | (unsigned)p[1] << 8;
}

/* Whether the one-byte instruction at a matches the byte ch. */
static int one(const unsigned char *a, int ch, int cflags)
{
    if (*a == R_CHAR)
        return ((cflags & REG_ICASE) ? tolower(ch) : ch) == a[1];
    if (*a == R_ANY)
        return !(ch == '\n' && (cflags & REG_NEWLINE));
    return a[1 + (ch >> 3)] >> (ch & 7) & 1;
}

/* Whether the match ending at e with the slots x is better than the one ending at be with y. */
static int better(const struct __mica_re *re, regoff_t e, const regoff_t *x, regoff_t be, const regoff_t *y)
{
    unsigned r, pass;
    regoff_t xs, ys;

    for (pass = 0; pass < 2; pass++) {
        if (pass && e != be)
            return e > be;
        for (r = 0; r < re->nrec; r++) {
            if (re->dir[r] == pass)
                continue;
            xs = x[2 * r];
            ys = y[2 * r];
            if ((xs < 0) != (ys < 0))
                return ys < 0;
            if (xs < 0)
                continue;
            if (!pass && x[2 * r + 1] - xs != y[2 * r + 1] - ys)
                return x[2 * r + 1] - xs < y[2 * r + 1] - ys;
            if (pass && xs != ys)
                return xs < ys;
            if (pass && x[2 * r + 1] != y[2 * r + 1])
                return x[2 * r + 1] > y[2 * r + 1];
        }
    }
    return 0;
}

int regexec(const regex_t *restrict preg, const char *restrict string, size_t nmatch, regmatch_t pmatch[restrict],
            int eflags)
{
    static const unsigned char lengths[] = __MICA_RE_LENGTHS;
    const struct __mica_re *re = preg->__re_prog;
    const unsigned char *code = re->code, *s = (const unsigned char *)string, *p;
    unsigned nslot = 2u * re->nrec, pc, i, k;
    int cf = re->cflags, quick = (cf & REG_NOSUB) || !nmatch, result = REG_NOMATCH;
    regoff_t len = (regoff_t)strlen(string), at, pos, end = -1, so, n, *slot, *best;
    struct stack st = { NULL, 0, 0 };
    struct entry *e;

    if (!(slot = malloc((2 * nslot + 1) * sizeof *slot)))
        return REG_ESPACE;
    best = slot + nslot;
    for (at = 0; at <= len && end < 0; at++) {
        for (i = 0; i < nslot; i++)
            slot[i] = -1;
        pc = 0;
        pos = at;
        st.sp = 0;
        for (;;) {
            p = code + pc;
            switch (*p) {
            case R_CHAR:
            case R_ANY:
            case R_SET:
                if (pos < len && one(p, s[pos], cf)) {
                    pos++;
                    pc += lengths[*p];
                    continue;
                }
                break;
            case R_BOL:
                if ((pos == 0 && !(eflags & REG_NOTBOL)) || ((cf & REG_NEWLINE) && pos > 0 && s[pos - 1] == '\n')) {
                    pc++;
                    continue;
                }
                break;
            case R_EOL:
                if ((pos == len && !(eflags & REG_NOTEOL)) || ((cf & REG_NEWLINE) && pos < len && s[pos] == '\n')) {
                    pc++;
                    continue;
                }
                break;
            case R_BREF:
                k = re->map[p[1]];
                so = slot[2 * k];
                n = slot[2 * k + 1] - so;
                if (so < 0 || n > len - pos)
                    break;
                while (n && ((cf & REG_ICASE) ? tolower(s[so]) == tolower(s[pos]) : s[so] == s[pos])) {
                    so++;
                    pos++;
                    n--;
                }
                if (n)
                    break;
                pc += 2;
                continue;
            case R_SAVE:
                k = get16(p + 1);
                if (!push(&st, K_UNDO, k, slot[k], 0))
                    goto space;
                slot[k] = pos;
                pc += 3;
                continue;
            case R_RESET:
                for (k = get16(p + 1); k < get16(p + 3); k++)
                    if (slot[k] >= 0) {
                        if (!push(&st, K_UNDO, k, slot[k], 0))
                            goto space;
                        slot[k] = -1;
                    }
                pc += 5;
                continue;
            case R_SPLIT:
                if (!push(&st, K_CHOICE, (pc + 3 + get16(p + 1)) & 0xFFFFu, pos, 0))
                    goto space;
                pc += 3;
                continue;
            case R_JMP:
                pc = (pc + 3 + get16(p + 1)) & 0xFFFFu;
                continue;
            case R_LOOP:
                pc = pos != slot[get16(p + 1)] ? (pc + 5 + get16(p + 3)) & 0xFFFFu : pc + 5;
                continue;
            case R_STAR: {
                unsigned mn = get16(p + 1), mx = get16(p + 3);

                for (n = 0; (mx == __MICA_RE_FOREVER || (unsigned)n < mx) && pos + n < len && one(p + 5, s[pos + n], cf); n++)
                    ;
                if ((unsigned)n < mn)
                    break;
                pc += 5 + lengths[p[5]];
                if ((unsigned)n > mn && !push(&st, K_RUN, pc, pos + (regoff_t)mn, n - (regoff_t)mn))
                    goto space;
                pos += n;
                continue;
            }
            default:
                if (quick) {
                    end = pos;
                    goto found;
                }
                if (end < 0 || better(re, pos, slot, end, best)) {
                    end = pos;
                    memcpy(best, slot, nslot * sizeof *slot);
                }
                break;
            }
            for (;;) {
                if (!st.sp)
                    goto next;
                e = st.e + --st.sp;
                if (e->kind == K_UNDO) {
                    slot[e->pc] = e->a;
                    continue;
                }
                pc = e->pc;
                if (e->kind == K_CHOICE) {
                    pos = e->a;
                    break;
                }
                pos = e->a + --e->n;
                if (e->n)
                    st.sp++;
                break;
            }
        }
    next:
        ;
    }
found:
    if (end >= 0) {
        result = 0;
        if (!quick) {
            pmatch[0].rm_so = at - 1;
            pmatch[0].rm_eo = end;
            for (i = 1; i < nmatch; i++)
                if (i <= preg->re_nsub) {
                    pmatch[i].rm_so = best[2 * re->map[i]];
                    pmatch[i].rm_eo = best[2 * re->map[i] + 1];
                } else
                    pmatch[i].rm_so = pmatch[i].rm_eo = -1;
        }
    }
    if (0) {
    space:
        result = REG_ESPACE;
    }
    free(st.e);
    free(slot);
    return result;
}
