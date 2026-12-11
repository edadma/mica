/* The state machine regexec runs a program without a back-reference on (__regex.h): every way through
   the program is followed at once, a byte of the string at a time, so the time is linear in the
   string's length and the program's size.

   A state is an instruction and, for an R_STAR m n, how many bytes it has taken so far (0 to n, or 0 to
   m when n is unbounded: past m the count no longer matters); then, inside repetitions under the
   mirror rule, how many of the open iterations around it began at the current position (__regex.h:
   those are kept apart). Each state holds at most one partial match, its slots: when two reach the
   same state at the same position, the better by __yalibc_re_cmp is kept, which __regex.h shows is the
   better whatever follows. A partial match starting earlier is better than one starting later (the
   whole match's START key comes first), so the matches started at every position run together and the
   leftmost wins; once a match is found no new one starts, and those started after it are dropped.

   At each position the moves that take no byte (saves, resets, splits, jumps, loops, anchors, an R_STAR
   having taken enough) are followed in program order over the states, again while a loop's jump back
   made a state better, which a loop's jump does once at most at one position: an iteration after it
   would be empty, which R_LOOP refuses. Then each state that takes a byte moves on with it.

   A history of ends (__regex.h's HIST key, a body holding no minimal repetition) is held as a rank:
   before each position the histories of the live partial matches, and of the best match found, are put
   in order and numbered 1, 2, ... times a step, the empty one 0; a body starting again adds 1, which
   places the longer list just after the one it grew from and before every other. The step is one more
   than the most times one body can start at one position (its copies in the program); past regoff_t's
   range, (states + 2) x step, regexec answers REG_ESPACE.

   A history under the mirror rule is held as a number too, but its order is a table: after each
   position's moves that take no byte, the partial matches about to take one, and the best match, are
   numbered 0, 1, ..., and for each such history the table holds how every two of them compare. During
   the moves an iteration ending gets a new number past those, naming the history it grew from and a
   copy of the slots it ended with; -1 is the empty history. Two histories are compared by the table
   where they part before the position, else iteration by iteration over the ones added since, and where
   one runs out first, by its next iteration (the other's, ended) against the open one (__regex.h): the
   values the open one has still to take lying past the position, an open record's end is taken as
   __YALIBC_RE_PAST.

   Memory per match: two tables of the states' slots, 2 x states x (2 nrec + 2 + histories) values,
   refused past __YALIBC_RE_VM_MAX with REG_ESPACE; states + 1 more values to rank them in; per
   instruction four 16-bit numbers, per state one and two bytes. Under the mirror rule: the tables of
   order, two of histories x (states + 1)^2 bytes, refused past __YALIBC_RE_REL_MAX and past what a
   size_t counts (REL_HALF); per iteration ended at one position a copy of the slots; the slots once
   more per such history. */
#include <regex.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "__regex.h"

#define NONE 0xFFFFu

/* The most bytes one of the two tables of order may take: half of __YALIBC_RE_REL_MAX, and no more than
   half of what a size_t counts, so that the two together are a size a size_t holds (a 16-bit size_t
   holds 65535, under __YALIBC_RE_REL_MAX). */
#define REL_HALF (__YALIBC_RE_REL_MAX / 2 < SIZE_MAX / 2 ? __YALIBC_RE_REL_MAX / 2 : (unsigned long)(SIZE_MAX / 2))

enum { LIVE = 1, DIRTY = 2 };

/* An iteration ended under the mirror rule at this position: the history it grew from and where its
   copy of the slots is in `all`. */
struct fresh {
    regoff_t from;
    unsigned at;
};

struct vm {
    const struct __yalibc_re *re;
    unsigned short *pcs;   /* per instruction: where it is */
    unsigned short *base;  /* per instruction: its first state; then the number of states */
    unsigned short *inner; /* per instruction: the innermost record around it; NONE for none */
    unsigned short *par;   /* per record: the record around it; NONE for none */
    unsigned short *ins;   /* per state: its instruction */
    unsigned short *mi;    /* per history: its number among those under the mirror rule; NONE for none */
    unsigned char *mb;     /* per record: 1 for the body of a repetition under the mirror rule */
    unsigned n, w, ws, step, sub, nm, k, kmax, nfr, frcap, nall, allcap, depth;
    regoff_t *lab[2], *tmp, *buf, *patch, *all, pos;
    unsigned char *on[2];
    signed char *rel[2];
    struct fresh *fr;
    unsigned *list;
    int again, err;
};

/* Two partial matches being compared: each its slots and its instruction, -1 for a match ended. */
struct side {
    const regoff_t *v;
    int o;
};

struct cx {
    struct vm *m;
    struct side a, b;
};

static const unsigned char lengths[] = __YALIBC_RE_LENGTHS;

static unsigned get16(const unsigned char *p)
{
    return p[0] | (unsigned)p[1] << 8;
}

/* The first state of the instruction at pc. */
static unsigned at(const struct vm *m, unsigned pc)
{
    unsigned lo = 0, hi = m->n - 1, mid;

    while (lo < hi) {
        mid = (lo + hi) / 2;
        if (m->pcs[mid] < pc)
            lo = mid + 1;
        else
            hi = mid;
    }
    return m->base[lo];
}

/* Whether record r is open at instruction o. */
static int open(const struct vm *m, unsigned r, unsigned o)
{
    unsigned q;

    for (q = m->inner[o]; q != NONE; q = m->par[q])
        if (q == r)
            return 1;
    return 0;
}

static int hc(void *ctx, unsigned i, const regoff_t *x, const regoff_t *y);

/* Side s, whose history of mirror history j is a list that ends before the other's, against e, the
   other's next iteration, ended: above 0 when s is the better. */
static int next(struct vm *m, unsigned j, const struct side *s, const regoff_t *e)
{
    const struct __yalibc_re *re = m->re;
    unsigned b = (re->col[4 *j] & 0x7FFFu) + 1, q;
    regoff_t *p;
    struct cx c;
    int d;

    if (s->o >= 0 && open(m, b, (unsigned)s->o)) {
        p = m->patch + (size_t)m->depth++ * m->w;
        memcpy(p, s->v, m->w * sizeof *p);
        for (q = m->inner[s->o]; q != NONE; q = m->par[q])
            p[2 * q + 1] = __YALIBC_RE_PAST;
        c.m = m;
        c.a.v = p;
        c.a.o = s->o;
        c.b.v = e;
        c.b.o = -1;
        d = __yalibc_re_cmp(re, p, e, re->col[4 *j + 1], re->col[4 *j + 2], hc, &c);
        m->depth--;
        return d;
    }
    return e[2 * b] != e[2 * b + 1] ? -1 : 1;
}

/* History a of side x against history b of side y, mirror history j (struct vm's comment). */
static int hcmp(struct vm *m, unsigned j, regoff_t a, const struct side *x, regoff_t b, const struct side *y)
{
    const struct __yalibc_re *re = m->re;
    regoff_t ra, rb, la = 0, lb = 0, n, more = -1, k = (regoff_t)m->k;
    struct cx c;
    int d = 0, e;

    for (ra = a; ra >= k; ra = m->fr[ra - k].from)
        la++;
    for (rb = b; rb >= k; rb = m->fr[rb - k].from)
        lb++;
    if (ra != rb) {
        if (ra < 0 || rb < 0)
            return 0;
        if ((d = m->rel[0][((size_t)m->mi[j] * m->k + (unsigned)ra) * m->k + (unsigned)rb]) != 0)
            return d;
    }
    for (n = la; n > lb; n--)
        a = m->fr[(more = a) - k].from;
    for (n = lb; n > la; n--)
        b = m->fr[(more = b) - k].from;
    c.m = m;
    c.a.o = c.b.o = -1;
    for (; a >= k; a = m->fr[a - k].from, b = m->fr[b - k].from) {
        c.a.v = m->all + m->fr[a - k].at;
        c.b.v = m->all + m->fr[b - k].at;
        if ((e = __yalibc_re_cmp(re, c.a.v, c.b.v, re->col[4 *j + 1], re->col[4 *j + 2], hc, &c)) != 0)
            d = e;
    }
    if (d)
        return d;
    if (la == lb) {
        la = x->o >= 0 && open(m, (re->col[4 * j] & 0x7FFFu) + 1, (unsigned)x->o);
        lb = y->o >= 0 && open(m, (re->col[4 * j] & 0x7FFFu) + 1, (unsigned)y->o);
        return (int)(la - lb);
    }
    if (la < lb)
        return next(m, j, x, m->all + m->fr[more - k].at);
    return -next(m, j, y, m->all + m->fr[more - k].at);
}

static int hc(void *ctx, unsigned i, const regoff_t *x, const regoff_t *y)
{
    struct cx *c = ctx, d;
    const struct __yalibc_re *re = c->m->re;
    unsigned k = re->hist[re->order[i] >> 2], j = k - c->m->ws;

    if (!(re->col[4 *j] >> 15))
        return (x[k] < y[k]) - (x[k] > y[k]);
    d.m = c->m;
    d.a.v = x;
    d.a.o = c->a.o;
    d.b.v = y;
    d.b.o = c->b.o;
    return hcmp(c->m, j, x[k], &d.a, y[k], &d.b);
}

/* Whether partial match v is better than d, both at instruction o (-1: v and d are ended matches). */
static int better(struct vm *m, const regoff_t *v, const regoff_t *d, int o)
{
    struct cx c;

    c.m = m;
    c.a.v = v;
    c.b.v = d;
    c.a.o = c.b.o = o;
    return __yalibc_re_cmp(m->re, v, d, 0, m->re->nkey, m->nm ? hc : NULL, &c) > 0;
}

/* The partial match v offered to state t of table x, from the place `from`: kept when the place it goes
   to has none or v is the better. */
static void offer(struct vm *m, int x, unsigned t, const regoff_t *v, unsigned from)
{
    unsigned o = m->ins[t], q, p = 0;
    regoff_t *d;

    for (q = m->inner[o]; q != NONE; q = m->par[q])
        if (m->mb[q] && v[2 * q] == m->pos)
            p++;
    p += t * m->sub;
    d = m->lab[x] + (size_t)p * m->w;
    if (!(m->on[x][p] & LIVE) || better(m, v, d, (int)o)) {
        memcpy(d, v, m->w * sizeof *v);
        m->on[x][p] = LIVE | DIRTY;
        if (p <= from)
            m->again = 1;
    }
}

/* The live partial match of table x at place p, or, for p the number of places, out (NULL when there is
   no match yet). */
static regoff_t *slots(struct vm *m, int x, unsigned p, regoff_t *out)
{
    if (p == m->base[m->n] * m->sub)
        return out;
    return (m->on[x][p] & LIVE) ? m->lab[x] + (size_t)p * m->w : NULL;
}

/* Table x's histories of ends, and out's, ranked afresh: each made a multiple of m->step by its place
   among the distinct ones, the empty history (0) kept 0, so that the iterations one position adds
   (fewer than m->step) cannot reach the next. */
static void rank(struct vm *m, int x, regoff_t *out)
{
    unsigned j, t, n, i, lo, hi, col, moved, places = m->base[m->n] * m->sub;
    regoff_t *v, h, *b = m->buf;

    for (j = 0; j < m->re->nhist; j++) {
        if (m->mi[j] != NONE)
            continue;
        col = m->ws + j;
        n = moved = 0;
        for (t = 0; t <= places; t++) {
            if (!(v = slots(m, x, t, out)) || !(h = v[col]))
                continue;
            for (i = n++; i > 0 && b[i - 1] > h; i--)
                b[i] = b[i - 1];
            b[i] = h;
            moved |= h % m->step != 0;
        }
        if (!moved)
            continue;
        for (i = lo = 0; i < n; i++)
            if (!lo || b[i] != b[lo - 1])
                b[lo++] = b[i];
        n = lo;
        for (t = 0; t <= places; t++) {
            if (!(v = slots(m, x, t, out)) || !(h = v[col]))
                continue;
            for (lo = 0, hi = n - 1; lo < hi;)
                if (b[i = (lo + hi) / 2] < h)
                    lo = i + 1;
                else
                    hi = i;
            v[col] = (regoff_t)((lo + 1) * m->step);
        }
    }
}

/* The iteration the slots m->tmp end under the mirror rule, history slot k: a new history number. The
   numbers stay below __YALIBC_RE_PAST: m->k is under 363 (the tables of order), and each number past it
   has its own copy of the slots, at least 8 values (a repetition's body and the minimal one in it are
   two records, besides the whole match's and the history's), so their count times 16 bytes or more
   fits in a size_t, no wider than regoff_t (a ptrdiff_t): fewer than __YALIBC_RE_PAST / 8 + 1.

   `all` grows only while one position's copies stay within ALL_MAX values, as many as one table of the
   slots may hold, else REG_ESPACE: a capacity grows to twice its old size and one copy more (w, at most
   ALL_MAX), so `all` stays under 3 x ALL_MAX values, and `fr` (a copy is 8 values or more) under
   3 x ALL_MAX / 4 + 8 entries; both counts fit an unsigned, and their bytes a size_t, as the
   declaration below checks where the library is compiled. No test reaches the bound: the most any
   pattern within __YALIBC_RE_VM_MAX was found to copy at one position is a few hundred values. */
#define ALL_MAX (__YALIBC_RE_VM_MAX / 2)

extern char __yalibc_re_all_fits[3 * ALL_MAX <= 65535u && 3 * ALL_MAX <= SIZE_MAX / sizeof(regoff_t)
                               && ALL_MAX / 4 * 3 + 8 <= SIZE_MAX / sizeof(struct fresh) ? 1 : -1];

static void ended(struct vm *m, unsigned k)
{
    struct fresh *f;
    regoff_t *a;
    unsigned cap;

    if (m->nfr == m->frcap) {
        cap = m->frcap * 2 + 8;
        if (!(f = realloc(m->fr, cap * sizeof *f))) {
            m->err = 1;
            return;
        }
        m->fr = f;
        m->frcap = cap;
    }
    if (m->nall + m->w > m->allcap) {
        cap = m->allcap * 2 + m->w;
        if (m->nall + m->w > ALL_MAX || !(a = realloc(m->all, cap * sizeof *a))) {
            m->err = 1;
            return;
        }
        m->all = a;
        m->allcap = cap;
    }
    m->fr[m->nfr].from = m->tmp[k];
    m->fr[m->nfr].at = m->nall;
    memcpy(m->all + m->nall, m->tmp, m->w * sizeof *a);
    m->nall += m->w;
    m->tmp[k] = (regoff_t)(m->k + m->nfr++);
}

/* Table x's partial matches moved, at position pos, by every move that takes no byte. */
static void closure(struct vm *m, int x, const unsigned char *s, regoff_t pos, regoff_t len, int eflags)
{
    const struct __yalibc_re *re = m->re;
    const unsigned char *code = re->code, *p;
    int cf = re->cflags;
    unsigned o, t, k, h, pc, q, c, mn;
    regoff_t *v;

    m->pos = pos;
    do {
        m->again = 0;
        for (o = 0; o < m->n; o++)
            for (q = m->base[o] * m->sub; q < m->base[o + 1] * m->sub; q++) {
                if (!(m->on[x][q] & DIRTY))
                    continue;
                m->on[x][q] = LIVE;
                t = q / m->sub;
                v = m->lab[x] + (size_t)q * m->w;
                p = code + (pc = m->pcs[o]);
                switch (*p) {
                case R_SAVE:
                    memcpy(m->tmp, v, m->w * sizeof *v);
                    m->tmp[k = get16(p + 1)] = pos;
                    if ((h = re->hist[k / 2]) != NONE) {
                        c = (h & 0x7FFFu) + re->nhist;
                        if (!(h & 0x8000u)) {
                            if (!(k & 1)) {
                                m->tmp[h] = m->mi[h - m->ws] != NONE ? -1 : 0;
                                m->tmp[c] = 0;
                            }
                        } else if (m->mi[(h &= 0x7FFFu) - m->ws] == NONE) {
                            if (!(k & 1) && v[k] >= 0)
                                m->tmp[h]++;
                        } else if (k & 1) {
                            mn = re->col[4 * (h - m->ws) + 3];
                            if (m->tmp[c] < (regoff_t)mn || m->tmp[k - 1] != pos)
                                ended(m, h);
                            if (m->err)
                                return;
                            if (m->tmp[c] < (regoff_t)mn)
                                m->tmp[c]++;
                        }
                    }
                    offer(m, x, m->base[o + 1], m->tmp, q);
                    break;
                case R_RESET:
                    memcpy(m->tmp, v, m->w * sizeof *v);
                    for (k = get16(p + 1); k < get16(p + 3); k++)
                        m->tmp[k] = -1;
                    offer(m, x, m->base[o + 1], m->tmp, q);
                    break;
                case R_SPLIT:
                    offer(m, x, m->base[o + 1], v, q);
                    offer(m, x, at(m, (pc + 3 + get16(p + 1)) & 0xFFFFu), v, q);
                    break;
                case R_JMP:
                    offer(m, x, at(m, (pc + 3 + get16(p + 1)) & 0xFFFFu), v, q);
                    break;
                case R_LOOP:
                    offer(m, x, pos != v[get16(p + 1)] ? at(m, (pc + 5 + get16(p + 3)) & 0xFFFFu) : m->base[o + 1],
                          v, q);
                    break;
                case R_BOL:
                    if ((pos == 0 && !(eflags & REG_NOTBOL)) || ((cf & REG_NEWLINE) && pos > 0 && s[pos - 1] == '\n'))
                        offer(m, x, m->base[o + 1], v, q);
                    break;
                case R_EOL:
                    if ((pos == len && !(eflags & REG_NOTEOL)) || ((cf & REG_NEWLINE) && pos < len && s[pos] == '\n'))
                        offer(m, x, m->base[o + 1], v, q);
                    break;
                case R_STAR:
                    if (t - m->base[o] >= get16(p + 1))
                        offer(m, x, m->base[o + 1], v, q);
                    break;
                }
            }
    } while (m->again);
}

/* The partial matches of table x about to take a byte, and out (when not NULL), numbered afresh under
   the mirror rule: the tables of order made for them, and each one's histories its number. */
static void renumber(struct vm *m, int x, regoff_t *out)
{
    const struct __yalibc_re *re = m->re;
    unsigned o, q, n = 0, a, b, j, places = m->base[m->n] * m->sub;
    const unsigned char *p;
    struct side sa, sb;
    signed char *r;
    regoff_t *v;
    int d;

    for (o = 0; o < m->n; o++) {
        p = re->code + m->pcs[o];
        if (*p == R_CHAR || *p == R_ANY || *p == R_SET || *p == R_STAR)
            for (q = m->base[o] * m->sub; q < m->base[o + 1] * m->sub; q++)
                if (m->on[x][q] & LIVE)
                    m->list[n++] = q;
    }
    if (out)
        m->list[n++] = places;
    for (j = 0; j < re->nhist; j++) {
        if (m->mi[j] == NONE)
            continue;
        r = m->rel[1] + (size_t)m->mi[j] * n * n;
        for (a = 0; a < n; a++) {
            sa.v = slots(m, x, m->list[a], out);
            sa.o = m->list[a] == places ? -1 : m->ins[m->list[a] / m->sub];
            r[a * n + a] = 0;
            for (b = a + 1; b < n; b++) {
                sb.v = slots(m, x, m->list[b], out);
                sb.o = m->list[b] == places ? -1 : m->ins[m->list[b] / m->sub];
                d = hcmp(m, j, sa.v[m->ws + j], &sa, sb.v[m->ws + j], &sb);
                r[a * n + b] = (signed char)d;
                r[b * n + a] = (signed char)-d;
            }
        }
    }
    for (a = 0; a < n; a++) {
        v = slots(m, x, m->list[a], out);
        for (j = 0; j < re->nhist; j++)
            if (m->mi[j] != NONE)
                v[m->ws + j] = (regoff_t)a;
    }
    r = m->rel[0];
    m->rel[0] = m->rel[1];
    m->rel[1] = r;
    m->k = n;
    m->nfr = m->nall = 0;
}

int __yalibc_re_vm(const struct __yalibc_re *re, const unsigned char *s, regoff_t len, int eflags, int quick,
                 regoff_t *out)
{
    const unsigned char *code = re->code, *p;
    unsigned o, t, c, cap, mx, pc, live, q, r, top, *stk = NULL;
    unsigned long states, places;
    int x = 0, result = REG_NOMATCH;
    regoff_t pos, *v;
    struct vm m;

    memset(&m, 0, sizeof m);
    m.re = re;
    m.ws = 2u * re->nrec + 2;
    m.w = m.ws + 2u * re->nhist;
    m.step = 1;
    for (pc = 0;; pc += code[pc] == R_STAR ? 5 + lengths[code[pc + 5]] : lengths[code[pc]]) {
        m.n++;
        if (code[pc] == R_MATCH)
            break;
    }
    /* Each instruction is one state or more, and each state one place or more, so a program whose
       instructions alone pass the tables' bound below is refused here, before its four numbers an
       instruction are made: their count then stays far within a size_t. */
    if ((unsigned long)m.n * m.w > __YALIBC_RE_VM_MAX / 2)
        goto space;
    if (!(m.pcs = malloc((4 * (m.n + 1) + 2 * re->nrec + re->nhist) * sizeof *m.pcs))
        || !(m.mb = malloc(re->nrec + 1)) || !(stk = malloc((re->nrec + 1) * sizeof *stk)))
        goto space;
    m.base = m.pcs + m.n;
    m.inner = m.base + m.n + 1;
    m.par = m.inner + m.n + 1;
    m.mi = m.par + re->nrec;
    memset(m.mb, 0, re->nrec + 1);
    for (c = 0; c < re->nhist; c++) {
        m.mi[c] = NONE;
        if (re->col[4 *c] >> 15) {
            m.mi[c] = (unsigned short)m.nm++;
            m.mb[(re->col[4 *c] & 0x7FFFu) + 1] = 1;
        }
    }
    for (r = 0; r < re->nrec; r++)
        m.par[r] = NONE;
    states = 0;
    top = 0;
    m.sub = 1;
    for (o = 0, pc = 0; o < m.n; o++) {
        m.pcs[o] = (unsigned short)pc;
        m.base[o] = (unsigned short)states;
        m.inner[o] = (unsigned short)(top ? stk[top - 1] : NONE);
        for (c = 1, q = 0; q < top; q++)
            c += m.mb[stk[q]];
        if (c > m.sub)
            m.sub = c;
        if (code[pc] == R_SAVE) {
            r = get16(code + pc + 1);
            if (r & 1)
                top--;
            else {
                if (m.par[r / 2] == NONE)
                    m.par[r / 2] = (unsigned short)(top ? stk[top - 1] : NONE);
                stk[top++] = r / 2;
            }
        }
        if (code[pc] == R_STAR) {
            mx = get16(code + pc + 3);
            states += (mx == __YALIBC_RE_FOREVER ? get16(code + pc + 1) : mx) + 1;
            pc += 5 + lengths[code[pc + 5]];
        } else {
            states++;
            pc += lengths[code[pc]];
        }
    }
    m.base[m.n] = (unsigned short)states;
    places = states * m.sub;
    if (places * m.w > __YALIBC_RE_VM_MAX / 2)
        goto space;
    for (c = 0; c < re->nhist; c++) {
        for (cap = 0, o = 0; o < m.n; o++)
            if (code[pc = m.pcs[o]] == R_SAVE && re->hist[get16(code + pc + 1) / 2] == ((m.ws + c) | 0x8000u)
                && !(code[pc + 1] & 1))
                cap++;
        if (cap >= m.step)
            m.step = cap + 1;
    }
    if ((states + 2) * m.step > PTRDIFF_MAX)
        goto space;
    m.kmax = (unsigned)places + 1;
    if (m.nm && ((unsigned long)m.nm * m.kmax * m.kmax > REL_HALF
                 || !(m.rel[0] = malloc((size_t)2 * m.nm * m.kmax * m.kmax))
                 || !(m.list = malloc(m.kmax * sizeof *m.list))
                 || !(m.patch = malloc((size_t)(m.nm + 1) * m.w * sizeof *m.patch))))
        goto space;
    if (m.nm)
        m.rel[1] = m.rel[0] + (size_t)m.nm * m.kmax * m.kmax;
    if (!(m.ins = malloc(states * sizeof *m.ins)))
        goto space;
    for (o = 0; o < m.n; o++)
        for (t = m.base[o]; t < m.base[o + 1]; t++)
            m.ins[t] = (unsigned short)o;
    if (!(m.lab[0] = malloc(((2 * places + 1) * m.w + places + 1) * sizeof *v)) || !(m.on[0] = malloc(2 * places)))
        goto space;
    m.lab[1] = m.lab[0] + places * m.w;
    m.tmp = m.lab[1] + places * m.w;
    m.buf = m.tmp + m.w;
    m.on[1] = m.on[0] + places;
    memset(m.on[0], 0, places);
    for (pos = 0;; pos++) {
        rank(&m, x, result ? NULL : out);
        if (result) {
            for (o = 0; o < m.w; o++)
                m.tmp[o] = o < m.ws ? -1 : o < m.ws + re->nhist && m.mi[o - m.ws] != NONE ? -1 : 0;
            m.tmp[m.ws - 2] = pos;
            m.pos = pos;
            offer(&m, x, 0, m.tmp, 0);
        }
        closure(&m, x, s, pos, len, eflags);
        if (m.err)
            goto space;
        q = m.base[m.n - 1] * m.sub;
        if (m.on[x][q] & LIVE) {
            v = m.lab[x] + (size_t)q * m.w;
            v[m.ws - 1] = pos;
            if (quick) {
                result = 0;
                break;
            }
            if (result || better(&m, v, out, -1)) {
                memcpy(out, v, m.w * sizeof *v);
                result = 0;
            }
        }
        if (pos == len)
            break;
        if (m.nm)
            renumber(&m, x, result ? NULL : out);
        memset(m.on[!x], 0, places);
        m.pos = pos + 1;
        live = 0;
        for (o = 0; o < m.n; o++) {
            p = code + m.pcs[o];
            if (*p != R_CHAR && *p != R_ANY && *p != R_SET && *p != R_STAR)
                continue;
            cap = m.base[o + 1] - m.base[o] - 1;
            for (c = 0; c <= cap; c++)
                for (q = (m.base[o] + c) * m.sub; q < (m.base[o] + c + 1) * m.sub; q++) {
                    t = m.base[o] + c;
                    v = m.lab[x] + (size_t)q * m.w;
                    if (!(m.on[x][q] & LIVE) || (!result && v[m.ws - 2] > out[m.ws - 2]))
                        continue;
                    if (*p != R_STAR) {
                        if (__yalibc_re_one(p, s[pos], re->cflags)) {
                            offer(&m, !x, m.base[o + 1], v, 0);
                            live = 1;
                        }
                    } else if ((get16(p + 3) == __YALIBC_RE_FOREVER || c < cap) && __yalibc_re_one(p + 5, s[pos], re->cflags)) {
                        offer(&m, !x, t + (c < cap), v, 0);
                        live = 1;
                    }
                }
        }
        x = !x;
        if (!live && !result)
            break;
    }
    if (0) {
    space:
        result = REG_ESPACE;
    }
    free(m.lab[0]);
    free(m.on[0]);
    free(m.ins);
    free(m.rel[1] && m.rel[1] < m.rel[0] ? m.rel[1] : m.rel[0]);
    free(m.list);
    free(m.patch);
    free(m.fr);
    free(m.all);
    free(stk);
    free(m.mb);
    free(m.pcs);
    return result;
}
