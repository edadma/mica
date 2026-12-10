/* The backtracking matcher regexec uses for a program holding a back-reference (__regex.h): every way
   the program can match is tried, over an explicit stack, so the C stack holds a fixed frame however
   long the string or the pattern.

   From each starting position in turn, every match is found; the first starting position with any wins
   (POSIX.1-2024 XBD 9.1), and of its matches the best by __mica_re_better is the answer. With `quick`
   the first match found is enough.

   The stack holds three kinds of entry: a choice (where to go on from, and at what position), a slot's
   value to put back, and a run of one-byte matches that can give a byte back. It grows from 32 entries
   to __MICA_RE_STACK_MAX; past that, or without memory, the answer is REG_ESPACE. So is a search
   taking more than __MICA_RE_STEP_MAX steps, a step being an instruction run or an entry taken back:
   trying every way can take time exponential in the string's length.

   A repetition's history (__regex.h's HIST key) is a list of nodes, one per iteration ended, each
   added with the undo of its body's start, so the nodes never outnumber the stack's entries; the
   start of the repetition's own undo puts back the history it emptied. The best match's lists are
   copied out, at most as many values again. */
#include <ctype.h>
#include <regex.h>
#include <stdlib.h>
#include <string.h>
#include "__regex.h"

enum { E_CHOICE, E_UNDO, E_RUN };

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

/* The iterations' histories (__regex.h): a history slot holds -1 for none or its last node in `val` and
   `prev`, which grow and shrink with the stack (a node's undo is above it); the best match's histories
   are copied into `best`, each a count followed by the positions in order. */
struct hist {
    regoff_t *val, *prev, *best;
    unsigned top, cap, btop, bcap;
};

/* x, a history of the current match, against y, one of the best: positions compared in order, the
   later the better; when one runs out first, the shorter is the better. */
static int compare(void *ctx, regoff_t x, regoff_t y)
{
    struct hist *h = ctx;
    regoff_t *b = h->best + y, nb = *b, nx = 0, i, k, d = 0;

    for (i = x; i >= 0; i = h->prev[i])
        nx++;
    for (i = x, k = nx; i >= 0; i = h->prev[i])
        if (--k < nb && h->val[i] != b[1 + k])
            d = h->val[i] > b[1 + k] ? 1 : -1;
    if (d)
        return d;
    return (nx < nb) - (nx > nb);
}

/* The current match's histories copied into h->best for out; 0 without memory. */
static int keep(struct hist *h, const struct __mica_re *re, const regoff_t *slot, regoff_t *out)
{
    unsigned j, ws = 2u * re->nrec + 2, need = h->top + re->nhist;
    regoff_t i, n, *b;

    if (need > h->bcap) {
        if (!(b = realloc(h->best, need * sizeof *b)))
            return 0;
        h->best = b;
        h->bcap = need;
    }
    h->btop = 0;
    for (j = 0; j < re->nhist; j++) {
        for (n = 0, i = slot[ws + j]; i >= 0; i = h->prev[i])
            n++;
        out[ws + j] = (regoff_t)h->btop;
        b = h->best + h->btop;
        *b = n;
        h->btop += (unsigned)n + 1;
        for (i = slot[ws + j]; i >= 0; i = h->prev[i])
            b[n--] = h->val[i];
    }
    return 1;
}

/* A node of value v after the one at p, its index; -1 without room. */
static regoff_t node(struct hist *h, regoff_t v, regoff_t p)
{
    regoff_t *a;

    if (h->top == h->cap) {
        if (!(a = realloc(h->val, 2 * (h->cap ? h->cap * 2 : 32) * sizeof *a)))
            return -1;
        memmove(a + (h->cap ? h->cap * 2 : 32), a + h->cap, h->top * sizeof *a);
        h->val = a;
        h->cap = h->cap ? h->cap * 2 : 32;
        h->prev = a + h->cap;
    }
    h->val[h->top] = v;
    h->prev[h->top] = p;
    return (regoff_t)h->top++;
}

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

int __mica_re_bt(const struct __mica_re *re, const unsigned char *s, regoff_t len, int eflags, int quick,
                 regoff_t *out)
{
    static const unsigned char lengths[] = __MICA_RE_LENGTHS;
    const unsigned char *code = re->code, *p;
    unsigned ws = 2u * re->nrec + 2, w = ws + re->nhist, pc, i, k, h;
    int cf = re->cflags, result = REG_NOMATCH;
    regoff_t at, pos, so, n, *slot;
    struct hist hs = { NULL, NULL, NULL, 0, 0, 0, 0 };
    unsigned long steps = 0;
    struct stack st = { NULL, 0, 0 };
    struct entry *e;

    if (!(slot = malloc(w * sizeof *slot)))
        return REG_ESPACE;
    for (at = 0; result; at++) {
        for (i = 0; i < w; i++)
            slot[i] = -1;
        slot[ws - 2] = at;
        hs.top = 0;
        pc = 0;
        pos = at;
        st.sp = 0;
        for (;;) {
            if (++steps > __MICA_RE_STEP_MAX)
                goto space;
            p = code + pc;
            switch (*p) {
            case R_CHAR:
            case R_ANY:
            case R_SET:
                if (pos < len && __mica_re_one(p, s[pos], cf)) {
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
                h = (k & 1) ? 0xFFFFu : re->hist[k / 2];
                n = h == 0xFFFFu ? 0 : (h & 0x8000u) ? slot[k] >= 0 : slot[h] + 3;
                if (!push(&st, E_UNDO, k, slot[k], n))
                    goto space;
                if (n == 1) {
                    h &= 0x7FFFu;
                    if ((so = node(&hs, pos, slot[h])) < 0)
                        goto space;
                    slot[h] = so;
                } else if (n)
                    slot[h] = -1;
                slot[k] = pos;
                pc += 3;
                continue;
            case R_RESET:
                for (k = get16(p + 1); k < get16(p + 3); k++)
                    if (slot[k] >= 0) {
                        if (!push(&st, E_UNDO, k, slot[k], 0))
                            goto space;
                        slot[k] = -1;
                    }
                pc += 5;
                continue;
            case R_SPLIT:
                if (!push(&st, E_CHOICE, (pc + 3 + get16(p + 1)) & 0xFFFFu, pos, 0))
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

                for (n = 0; (mx == __MICA_RE_FOREVER || (unsigned)n < mx) && pos + n < len
                            && __mica_re_one(p + 5, s[pos + n], cf);
                     n++)
                    ;
                if ((unsigned)n < mn)
                    break;
                pc += 5 + lengths[p[5]];
                if ((unsigned)n > mn && !push(&st, E_RUN, pc, pos + (regoff_t)mn, n - (regoff_t)mn))
                    goto space;
                pos += n;
                continue;
            }
            default:
                slot[ws - 1] = pos;
                if (quick) {
                    result = 0;
                    goto done;
                }
                if (result || __mica_re_better(re, slot, out, compare, &hs)) {
                    result = 0;
                    memcpy(out, slot, w * sizeof *slot);
                    if (!keep(&hs, re, slot, out))
                        goto space;
                }
                break;
            }
            for (;;) {
                if (!st.sp)
                    goto next;
                if (++steps > __MICA_RE_STEP_MAX)
                    goto space;
                e = st.e + --st.sp;
                if (e->kind == E_UNDO) {
                    h = re->hist[e->pc / 2] & 0x7FFFu;
                    if (e->n == 1) {
                        hs.top = (unsigned)slot[h];
                        slot[h] = hs.prev[slot[h]];
                    } else if (e->n)
                        slot[h] = e->n - 3;
                    slot[e->pc] = e->a;
                    continue;
                }
                pc = e->pc;
                if (e->kind == E_CHOICE) {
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
        if (at == len)
            break;
    }
    if (0) {
    space:
        result = REG_ESPACE;
    }
done:
    free(st.e);
    free(hs.val);
    free(hs.best);
    free(slot);
    return result;
}
