/* The state machine regexec runs a program without a back-reference on (__regex.h): every way through
   the program is followed at once, a byte of the string at a time, so the time is linear in the
   string's length and the program's size.

   A state is an instruction and, for an R_STAR m n, how many bytes it has taken so far (0 to n, or 0 to
   m when n is unbounded: past m the count no longer matters). Each state holds at most one partial
   match, its slots: when two reach the same state at the same position, the better by
   __mica_re_better is kept, which __regex.h shows is the better whatever follows. A partial match
   starting earlier is better than one starting later (the whole match's START key comes first), so the
   matches started at every position run together and the leftmost wins; once a match is found no new
   one starts, and those started after it are dropped.

   At each position the moves that take no byte (saves, resets, splits, jumps, loops, anchors, an R_STAR
   having taken enough) are followed in program order over the states, again while a loop's jump back
   made a state better, which a loop's jump does once at most at one position: an iteration after it
   would be empty, which R_LOOP refuses. Then each state that takes a byte moves on with it.

   A repetition's history (__regex.h's HIST key) is held as a rank: before each position the
   histories of the live partial matches, and of the best match found, are put in order and numbered
   1, 2, ... times a step, the empty one 0; a body starting again adds 1, which places the longer list
   just after the one it grew from and before every other. The step is one more than the most times
   one body can start at one position (its copies in the program); past regoff_t's range, (states + 2)
   x step, regexec answers REG_ESPACE.

   Memory per match: two tables of the states' slots, 2 x states x (2 nrec + 2 + histories) values,
   refused past __MICA_RE_VM_MAX with REG_ESPACE; states + 1 more values to rank them in; per
   instruction two 16-bit numbers; two bytes per state. */
#include <regex.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "__regex.h"

enum { LIVE = 1, DIRTY = 2 };

struct vm {
    const struct __mica_re *re;
    unsigned short *pcs;  /* per instruction: where it is */
    unsigned short *base; /* per instruction: its first state; then the number of states */
    unsigned n, w, ws, step; /* step: the ranks' spacing */
    regoff_t *lab[2], *tmp, *buf;
    unsigned char *on[2];
    int again;
};

static const unsigned char lengths[] = __MICA_RE_LENGTHS;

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

/* The partial match v offered to state t of table x, from state `from`: kept when t has none or v is
   the better. */
static void offer(struct vm *m, int x, unsigned t, const regoff_t *v, unsigned from)
{
    regoff_t *d = m->lab[x] + (size_t)t * m->w;

    if (!(m->on[x][t] & LIVE) || __mica_re_better(m->re, v, d, NULL, NULL)) {
        memcpy(d, v, m->w * sizeof *v);
        m->on[x][t] = LIVE | DIRTY;
        if (t <= from)
            m->again = 1;
    }
}

/* The live partial match of table x at state t, or, for t the number of states, out (NULL when there is
   no match yet). */
static regoff_t *slots(struct vm *m, int x, unsigned t, regoff_t *out)
{
    if (t == m->base[m->n])
        return out;
    return (m->on[x][t] & LIVE) ? m->lab[x] + (size_t)t * m->w : NULL;
}

/* Table x's histories, and out's, ranked afresh: each made a multiple of m->step by its place among the
   distinct ones, the empty history (0) kept 0, so that the iterations one position adds (fewer than
   m->step) cannot reach the next. */
static void rank(struct vm *m, int x, regoff_t *out)
{
    unsigned j, t, n, i, lo, hi, col, moved;
    regoff_t *v, h, *b = m->buf;

    for (j = 0; j < m->re->nhist; j++) {
        col = m->ws + j;
        n = moved = 0;
        for (t = 0; t <= m->base[m->n]; t++) {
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
        for (t = 0; t <= m->base[m->n]; t++) {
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

/* Table x's partial matches moved, at position pos, by every move that takes no byte. */
static void closure(struct vm *m, int x, const unsigned char *s, regoff_t pos, regoff_t len, int eflags)
{
    const unsigned char *code = m->re->code, *p;
    int cf = m->re->cflags;
    unsigned o, t, k, pc;
    regoff_t *v;

    do {
        m->again = 0;
        for (o = 0; o < m->n; o++)
            for (t = m->base[o]; t < m->base[o + 1]; t++) {
                if (!(m->on[x][t] & DIRTY))
                    continue;
                m->on[x][t] = LIVE;
                v = m->lab[x] + (size_t)t * m->w;
                p = code + (pc = m->pcs[o]);
                switch (*p) {
                case R_SAVE:
                    memcpy(m->tmp, v, m->w * sizeof *v);
                    m->tmp[k = get16(p + 1)] = pos;
                    if (!(k & 1) && (k = m->re->hist[k / 2]) != 0xFFFFu) {
                        if (!(k & 0x8000u))
                            m->tmp[k] = 0;
                        else if (v[get16(p + 1)] >= 0)
                            m->tmp[k & 0x7FFFu]++;
                    }
                    offer(m, x, m->base[o + 1], m->tmp, t);
                    break;
                case R_RESET:
                    memcpy(m->tmp, v, m->w * sizeof *v);
                    for (k = get16(p + 1); k < get16(p + 3); k++)
                        m->tmp[k] = -1;
                    offer(m, x, m->base[o + 1], m->tmp, t);
                    break;
                case R_SPLIT:
                    offer(m, x, m->base[o + 1], v, t);
                    offer(m, x, at(m, (pc + 3 + get16(p + 1)) & 0xFFFFu), v, t);
                    break;
                case R_JMP:
                    offer(m, x, at(m, (pc + 3 + get16(p + 1)) & 0xFFFFu), v, t);
                    break;
                case R_LOOP:
                    offer(m, x, pos != v[get16(p + 1)] ? at(m, (pc + 5 + get16(p + 3)) & 0xFFFFu) : m->base[o + 1],
                          v, t);
                    break;
                case R_BOL:
                    if ((pos == 0 && !(eflags & REG_NOTBOL)) || ((cf & REG_NEWLINE) && pos > 0 && s[pos - 1] == '\n'))
                        offer(m, x, m->base[o + 1], v, t);
                    break;
                case R_EOL:
                    if ((pos == len && !(eflags & REG_NOTEOL)) || ((cf & REG_NEWLINE) && pos < len && s[pos] == '\n'))
                        offer(m, x, m->base[o + 1], v, t);
                    break;
                case R_STAR:
                    if (t - m->base[o] >= get16(p + 1))
                        offer(m, x, m->base[o + 1], v, t);
                    break;
                }
            }
    } while (m->again);
}

int __mica_re_vm(const struct __mica_re *re, const unsigned char *s, regoff_t len, int eflags, int quick,
                 regoff_t *out)
{
    const unsigned char *code = re->code, *p;
    unsigned o, t, c, cap, mx, pc, live;
    unsigned long states;
    int x = 0, result = REG_NOMATCH;
    regoff_t pos, *v;
    struct vm m;

    memset(&m, 0, sizeof m);
    m.re = re;
    m.ws = 2u * re->nrec + 2;
    m.w = m.ws + re->nhist;
    m.step = 1;
    for (pc = 0;; pc += code[pc] == R_STAR ? 5 + lengths[code[pc + 5]] : lengths[code[pc]]) {
        m.n++;
        if (code[pc] == R_MATCH)
            break;
    }
    if (!(m.pcs = malloc(2 * (m.n + 1) * sizeof *m.pcs)))
        return REG_ESPACE;
    m.base = m.pcs + m.n;
    states = 0;
    for (o = 0, pc = 0; o < m.n; o++) {
        m.pcs[o] = (unsigned short)pc;
        m.base[o] = (unsigned short)states;
        if (code[pc] == R_STAR) {
            mx = get16(code + pc + 3);
            states += (mx == __MICA_RE_FOREVER ? get16(code + pc + 1) : mx) + 1;
            pc += 5 + lengths[code[pc + 5]];
        } else {
            states++;
            pc += lengths[code[pc]];
        }
        if (states * m.w > __MICA_RE_VM_MAX / 2)
            goto space;
    }
    m.base[m.n] = (unsigned short)states;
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
    if (!(m.lab[0] = malloc(((2 * states + 1) * m.w + states + 1) * sizeof *v)) || !(m.on[0] = malloc(2 * states)))
        goto space;
    m.lab[1] = m.lab[0] + states * m.w;
    m.tmp = m.lab[1] + states * m.w;
    m.buf = m.tmp + m.w;
    m.on[1] = m.on[0] + states;
    memset(m.on[0], 0, states);
    for (pos = 0;; pos++) {
        rank(&m, x, result ? NULL : out);
        if (result) {
            for (o = 0; o < m.w; o++)
                m.tmp[o] = o < m.ws ? -1 : 0;
            m.tmp[m.ws - 2] = pos;
            offer(&m, x, 0, m.tmp, 0);
        }
        closure(&m, x, s, pos, len, eflags);
        t = m.base[m.n - 1];
        if (m.on[x][t] & LIVE) {
            v = m.lab[x] + (size_t)t * m.w;
            v[m.ws - 1] = pos;
            if (quick) {
                result = 0;
                break;
            }
            if (result || __mica_re_better(re, v, out, NULL, NULL)) {
                memcpy(out, v, m.w * sizeof *v);
                result = 0;
            }
        }
        if (pos == len)
            break;
        memset(m.on[!x], 0, states);
        live = 0;
        for (o = 0; o < m.n; o++) {
            p = code + m.pcs[o];
            if (*p != R_CHAR && *p != R_ANY && *p != R_SET && *p != R_STAR)
                continue;
            cap = m.base[o + 1] - m.base[o] - 1;
            for (c = 0; c <= cap; c++) {
                t = m.base[o] + c;
                v = m.lab[x] + (size_t)t * m.w;
                if (!(m.on[x][t] & LIVE) || (!result && v[m.ws - 2] > out[m.ws - 2]))
                    continue;
                if (*p != R_STAR) {
                    if (__mica_re_one(p, s[pos], re->cflags)) {
                        offer(&m, !x, m.base[o + 1], v, 0);
                        live = 1;
                    }
                } else if ((get16(p + 3) == __MICA_RE_FOREVER || c < cap) && __mica_re_one(p + 5, s[pos], re->cflags)) {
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
    free(m.pcs);
    return result;
}
