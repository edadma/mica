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
   trying every way can take time exponential in the string's length. */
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
    unsigned w = 2u * re->nrec + 2, pc, i, k;
    int cf = re->cflags, result = REG_NOMATCH;
    regoff_t at, pos, so, n, *slot;
    unsigned long steps = 0;
    struct stack st = { NULL, 0, 0 };
    struct entry *e;

    if (!(slot = malloc(w * sizeof *slot)))
        return REG_ESPACE;
    for (at = 0; result; at++) {
        for (i = 0; i < w; i++)
            slot[i] = -1;
        slot[w - 2] = at;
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
                if (!push(&st, E_UNDO, k, slot[k], 0))
                    goto space;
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
                slot[w - 1] = pos;
                if (quick) {
                    result = 0;
                    goto done;
                }
                if (result || __mica_re_better(re, slot, out)) {
                    result = 0;
                    memcpy(out, slot, w * sizeof *slot);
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
    free(slot);
    return result;
}
