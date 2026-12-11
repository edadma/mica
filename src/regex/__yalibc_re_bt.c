/* The backtracking matcher regexec uses for a program holding a back-reference (__regex.h): every way
   the program can match is tried, over an explicit stack, so the C stack holds a fixed frame however
   long the string or the pattern.

   From each starting position in turn, every match is found; the first starting position with any wins
   (POSIX.1-2024 XBD 9.1), and of its matches the best by __yalibc_re_cmp is the answer. With `quick`
   the first match found is enough.

   The stack holds three kinds of entry: a choice (where to go on from, and at what position), a slot's
   value to put back, and a run of one-byte matches that can give a byte back. It grows from 32 entries
   to __YALIBC_RE_STACK_MAX; past that, or without memory, the answer is REG_ESPACE. So is a search
   taking more than __YALIBC_RE_STEP_MAX steps, a step being an instruction run or an entry taken back:
   trying every way can take time exponential in the string's length.

   A repetition's history (__regex.h's HIST key) is a list of nodes, one per iteration, each added
   with the undo of its body's start (an iteration's end) or, under the mirror rule, of its body's end
   (the iteration's slots, copied whole), so the nodes never outnumber the stack's entries; the start
   of the repetition's own undo puts back the history it emptied. The best match's nodes are copied
   out whole, at most as many values again. */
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

/* The nodes of the histories: node i follows node prev[i] (-1: the first) and holds val[i], an
   iteration's end or, under the mirror rule, where its copy of the slots starts in `all`. All of them
   grow and shrink with the stack (a node's undo is above it). */
struct nodes {
    regoff_t *val, *prev, *all;
    unsigned top, cap, atop, acap;
};

/* The current match's nodes (cur) and the best match's (best), copied whole. */
struct hist {
    const struct __yalibc_re *re;
    struct nodes cur, best;
};

/* The history of key i in x, slots of the current match (or a node's copy of them), against the one in
   y, the best match's: iteration by iteration from the first, the first that differs deciding, then by
   which runs out first (__regex.h). */
static int compare(void *ctx, unsigned i, const regoff_t *x, const regoff_t *y)
{
    struct hist *h = ctx;
    const struct __yalibc_re *re = h->re;
    unsigned k = re->hist[re->order[i] >> 2], c = k - 2u * re->nrec - 2, body = (re->col[4 *c] & 0x7FFFu) + 1;
    regoff_t a = x[k], b = y[k], lx = 0, ly = 0, n, more = -1;
    int d = 0, e, mirror = re->col[4 *c] >> 15;
    const struct nodes *p = &h->best;

    for (n = a; n >= 0; n = h->cur.prev[n])
        lx++;
    for (n = b; n >= 0; n = h->best.prev[n])
        ly++;
    for (n = lx; n > ly; n--) {
        p = &h->cur;
        a = h->cur.prev[more = a];
    }
    for (n = ly; n > lx; n--)
        b = h->best.prev[more = b];
    for (; a >= 0; a = h->cur.prev[a], b = h->best.prev[b]) {
        if (mirror)
            e = __yalibc_re_cmp(re, h->cur.all + h->cur.val[a], h->best.all + h->best.val[b], re->col[4 *c + 1],
                              re->col[4 *c + 2], compare, h);
        else
            e = (h->cur.val[a] > h->best.val[b]) - (h->cur.val[a] < h->best.val[b]);
        if (e)
            d = e;
    }
    if (d || lx == ly)
        return d;
    if (!mirror)
        return lx < ly ? 1 : -1;
    e = p->all[p->val[more] + 2 * body] != p->all[p->val[more] + 2 * body + 1];
    return (e == (p == &h->cur)) * 2 - 1;
}

/* The current match's nodes copied whole for out; 0 without memory. */
static int keep(struct hist *h)
{
    regoff_t *a;
    unsigned n = h->cur.top;

    if (h->best.cap < n) {
        if (!(a = realloc(h->best.val, 2 * n * sizeof *a)))
            return 0;
        h->best.val = a;
        h->best.prev = a + n;
        h->best.cap = n;
    }
    if (h->best.acap < h->cur.atop) {
        if (!(a = realloc(h->best.all, h->cur.atop * sizeof *a)))
            return 0;
        h->best.all = a;
        h->best.acap = h->cur.atop;
    }
    memcpy(h->best.val, h->cur.val, h->cur.top * sizeof *a);
    memcpy(h->best.prev, h->cur.prev, h->cur.top * sizeof *a);
    memcpy(h->best.all, h->cur.all, h->cur.atop * sizeof *a);
    return 1;
}

/* A node of value v after the one at p, its index; -1 without room. With w, v is ignored: the node
   holds a copy of the w slots s. */
static regoff_t node(struct nodes *h, regoff_t v, regoff_t p, const regoff_t *s, unsigned w)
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
    if (w) {
        if (h->atop + w > h->acap) {
            if (!(a = realloc(h->all, (h->acap * 2 + w) * sizeof *a)))
                return -1;
            h->all = a;
            h->acap = h->acap * 2 + w;
        }
        memcpy(h->all + h->atop, s, w * sizeof *a);
        v = (regoff_t)h->atop;
        h->atop += w;
    }
    h->val[h->top] = v;
    h->prev[h->top] = p;
    return (regoff_t)h->top++;
}

static int push(struct stack *s, int kind, unsigned pc, regoff_t a, regoff_t n)
{
    struct entry *e;

    if (s->sp == s->cap) {
        if (s->cap == __YALIBC_RE_STACK_MAX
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

int __yalibc_re_bt(const struct __yalibc_re *re, const unsigned char *s, regoff_t len, int eflags, int quick,
                 regoff_t *out)
{
    static const unsigned char lengths[] = __YALIBC_RE_LENGTHS;
    const unsigned char *code = re->code, *p;
    unsigned ws = 2u * re->nrec + 2, w = ws + 2u * re->nhist, pc, i, k, h;
    int cf = re->cflags, result = REG_NOMATCH, mirror = 0;
    regoff_t at, pos, so, n, *slot;
    struct hist hs;
    unsigned long steps = 0;
    struct stack st = { NULL, 0, 0 };
    struct entry *e;

    memset(&hs, 0, sizeof hs);
    hs.re = re;
    if (!(slot = malloc(w * sizeof *slot)))
        return REG_ESPACE;
    for (at = 0; result; at++) {
        for (i = 0; i < w; i++)
            slot[i] = -1;
        slot[ws - 2] = at;
        hs.cur.top = hs.cur.atop = 0;
        pc = 0;
        pos = at;
        st.sp = 0;
        for (;;) {
            if (++steps > __YALIBC_RE_STEP_MAX)
                goto space;
            p = code + pc;
            switch (*p) {
            case R_CHAR:
            case R_ANY:
            case R_SET:
                if (pos < len && __yalibc_re_one(p, s[pos], cf)) {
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
                h = re->hist[k / 2];
                n = 0;
                if (h != 0xFFFFu) {
                    i = (h & 0x7FFFu) - ws;
                    mirror = re->col[4 * i] >> 15;
                    i = (h & 0x7FFFu) + re->nhist;
                    so = slot[i];
                    if (!(h & 0x8000u)) {
                        if (!(k & 1)) {
                            n = slot[h] + 3;
                            so = mirror ? 0 : so;
                        }
                    } else if (!mirror)
                        n = !(k & 1) && slot[k] >= 0;
                    else if (k & 1) {
                        n = so >= re->col[4 * (i - re->nhist - ws) + 3] && slot[k - 1] == pos ? 0 : 1;
                        if (so < re->col[4 * (i - re->nhist - ws) + 3])
                            so++;
                    }
                    if (so != slot[i]) {
                        if (!push(&st, E_UNDO, i, slot[i], 0))
                            goto space;
                        slot[i] = so;
                    }
                }
                if (!push(&st, E_UNDO, k, slot[k], n))
                    goto space;
                slot[k] = pos;
                if (n == 1) {
                    h &= 0x7FFFu;
                    if ((so = node(&hs.cur, pos, slot[h], slot, mirror ? w : 0)) < 0)
                        goto space;
                    slot[h] = so;
                } else if (n)
                    slot[h] = -1;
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

                for (n = 0; (mx == __YALIBC_RE_FOREVER || (unsigned)n < mx) && pos + n < len
                            && __yalibc_re_one(p + 5, s[pos + n], cf);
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
                if (result || __yalibc_re_cmp(re, slot, out, 0, re->nkey, compare, &hs) > 0) {
                    result = 0;
                    memcpy(out, slot, w * sizeof *slot);
                    if (!keep(&hs))
                        goto space;
                }
                break;
            }
            for (;;) {
                if (!st.sp)
                    goto next;
                if (++steps > __YALIBC_RE_STEP_MAX)
                    goto space;
                e = st.e + --st.sp;
                if (e->kind == E_UNDO) {
                    h = e->n ? re->hist[e->pc / 2] & 0x7FFFu : 0;
                    if (e->n == 1) {
                        hs.cur.top = (unsigned)slot[h];
                        if (re->col[4 *(h - ws)] >> 15)
                            hs.cur.atop = (unsigned)hs.cur.val[slot[h]];
                        slot[h] = hs.cur.prev[slot[h]];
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
    free(hs.cur.val);
    free(hs.cur.all);
    free(hs.best.val);
    free(hs.best.all);
    free(slot);
    return result;
}
