/* regcomp: compiles a basic (BRE) or, with REG_EXTENDED, an extended (ERE) regular expression of
   POSIX.1-2024 (XBD 9) into the program __regex.h describes, without recursion: an open
   subexpression is a frame on a stack of its own, and a repetition is code inserted around its atom.

   The grammars: ordinary characters; '.'; bracket expressions; '^' and '$' (in a BRE an anchor only
   at the start, after "\(" or "\|", and at the end, before "\)" or "\|"; elsewhere the character);
   subexpressions "\(...\)" or "(...)"; back-references "\1" to "\9", in either grammar, to a
   subexpression already closed; '*', and in an ERE '+', '?' and "{m,n}", in a BRE "\{m,n\}" and,
   as POSIX.1-2024 lets an implementation choose, "\+" and "\?"; alternation, '|' or "\|"; and in an
   ERE a repetition followed by '?' takes the shortest match (the longest under REG_MINIMAL). In a
   BRE a repetition with nothing before it is the character; in an ERE it is REG_BADRPT, as after '^'
   or '$'. An ERE's ')' with no '(' is the character, as XBD 9.4.3 has it. A backslash before any
   other character makes it ordinary. A repetition of a repetition repeats it. */
#include <ctype.h>
#include <limits.h>
#include <regex.h>
#include <stdlib.h>
#include <string.h>
#include <wctype.h>
#include "__regex.h"

#define NONE 0xFFFFu

/* What an open subexpression's branch has last: nothing, an anchor, one byte's instruction, a
   capturing subexpression, or anything else. */
enum { A_NONE, A_ANCHOR, A_ONE, A_GROUP, A_MANY };

struct frame {
    unsigned short start;  /* where the subexpression's code starts, at its record's R_SAVE */
    unsigned short branch; /* where the branch being compiled starts */
    unsigned short chain;  /* the last of the branches' closing jumps, each holding the one before */
    unsigned short rec;    /* the subexpression's record; NONE for the whole pattern */
    unsigned short num;    /* the subexpression's number */
    unsigned short atom;   /* where the branch's last atom starts */
    unsigned short arec;   /* the first record the last atom holds */
    unsigned char kind;    /* what the last atom is */
};

struct cc {
    unsigned char *code;
    unsigned len, cap;
    unsigned short *map;
    unsigned char *dir;
    unsigned nrec, nsub;
    int err;
};

static const unsigned char lengths[] = __YALIBC_RE_LENGTHS;

static void put16(unsigned char *p, unsigned v)
{
    p[0] = (unsigned char)v;
    p[1] = (unsigned char)(v >> 8);
}

static unsigned get16(const unsigned char *p)
{
    return p[0] | (unsigned)p[1] << 8;
}

/* n bytes made at `at`, the code from there on moved past them; NULL, with REG_ESPACE, when the
   program would pass its bound or there is no memory. */
static unsigned char *room(struct cc *c, unsigned at, unsigned n)
{
    unsigned char *p;

    if (c->err)
        return NULL;
    if (n > __YALIBC_RE_PROG_MAX - c->len) {
        c->err = REG_ESPACE;
        return NULL;
    }
    if (c->len + n > c->cap) {
        unsigned cap = c->cap * 2 > c->len + n ? c->cap * 2 : c->len + n;

        if (!(p = realloc(c->code, cap))) {
            c->err = REG_ESPACE;
            return NULL;
        }
        c->code = p;
        c->cap = cap;
    }
    memmove(c->code + at + n, c->code + at, c->len - at);
    c->len += n;
    return c->code + at;
}

/* Instruction op with the 16-bit operands a and b at `at`. */
static void op(struct cc *c, unsigned at, int code, unsigned a, unsigned b)
{
    unsigned n = lengths[code];
    unsigned char *p = room(c, at, n);

    if (p) {
        p[0] = (unsigned char)code;
        if (n == 2)
            p[1] = (unsigned char)a;
        else if (n >= 3)
            put16(p + 1, a);
        if (n == 5)
            put16(p + 3, b);
    }
}

/* k records made at number r, the records from r on renumbered past them in the code from `from` on
   (which names only those) and in the subexpressions' map. Called only while c->err is 0. */
static void records(struct cc *c, unsigned r, unsigned k, unsigned from)
{
    unsigned char *d;
    unsigned i;

    if (!(d = realloc(c->dir, c->nrec + k))) {
        c->err = REG_ESPACE;
        return;
    }
    c->dir = d;
    memmove(d + r + k, d + r, c->nrec - r);
    memset(d + r, 0, k);
    c->nrec += k;
    for (i = from; i < c->len; i += lengths[c->code[i]])
        if (c->code[i] == R_SAVE || c->code[i] == R_RESET || c->code[i] == R_LOOP) {
            put16(c->code + i + 1, get16(c->code + i + 1) + 2 * k);
            if (c->code[i] == R_RESET)
                put16(c->code + i + 3, get16(c->code + i + 3) + 2 * k);
        }
    for (i = 1; i <= c->nsub; i++)
        if (c->map[i] >= r)
            c->map[i] += k;
}

/* The branch's last atom repeated from mn to mx times (mx __YALIBC_RE_FOREVER for no bound), its record
   taking the shorter match when `mini`. One byte's instruction becomes R_STAR; anything else is copied:
   mn times, then either a loop of one more, left after an empty iteration, or mx - mn copies each
   skipped to the end. Each iteration first clears the records within it, so that those the last
   iteration took no part in report -1. */
static void repeat(struct cc *c, struct frame *f, unsigned mn, unsigned mx, int mini)
{
    unsigned at = f->atom, r = f->arec, body, b, i;
    unsigned char *copy, *p;

    if (f->kind == A_ONE) {
        records(c, r, 1, at);
        op(c, at, R_STAR, mn, mx);
        op(c, at, R_SAVE, 2 * r, 0);
        op(c, c->len, R_SAVE, 2 * r + 1, 0);
    } else {
        records(c, r, f->kind == A_GROUP ? 1 : 2, at);
        body = r + 1;
        if (f->kind != A_GROUP) {
            op(c, at, R_SAVE, 2 * body, 0);
            op(c, c->len, R_SAVE, 2 * body + 1, 0);
        }
        if (c->nrec > body + 1)
            op(c, at, R_RESET, 2 * body + 2, 2 * c->nrec);
        if (c->err)
            return;
        b = c->len - at;
        if (!(copy = malloc(b))) {
            c->err = REG_ESPACE;
            return;
        }
        memcpy(copy, c->code + at, b);
        c->len = at;
        op(c, c->len, R_SAVE, 2 * r, 0);
        for (i = 0; i < mn; i++)
            if ((p = room(c, c->len, b)) != NULL)
                memcpy(p, copy, b);
        if (mx == __YALIBC_RE_FOREVER) {
            op(c, c->len, R_SPLIT, b + 5, 0);
            if ((p = room(c, c->len, b)) != NULL)
                memcpy(p, copy, b);
            op(c, c->len, R_LOOP, 2 * body, 0u - (b + 8));
        } else
            for (i = mn; i < mx; i++) {
                op(c, c->len, R_SPLIT, (mx - i - 1) * (b + 3) + b, 0);
                if ((p = room(c, c->len, b)) != NULL)
                    memcpy(p, copy, b);
            }
        op(c, c->len, R_SAVE, 2 * r + 1, 0);
        free(copy);
    }
    if (c->err)
        return;
    c->dir[r] = (unsigned char)(mini | (f->kind == A_ONE ? 0 : 2));
    f->kind = A_MANY;
}

/* The comparison's keys for the finished program (__regex.h), their number into *nkey, followed by
   the n records' history slots and the histories' three values each (struct __yalibc_re's col), their
   number into *nhist; NULL without memory.
   Which record holds which comes from the program: the records' R_SAVEs nest as their text does. A
   record no R_SAVE names (one repeated zero times) never takes part and has no key. */
static unsigned short *keys(struct cc *c, unsigned *nkey, unsigned *nhist)
{
    unsigned n = c->nrec, i, r, s, top = 0, k = 0, h = 0;
    unsigned short *w, *key, *par, *last, *stk, *lm, *hist, *col;
    unsigned char *mk;

    for (r = 0; r < n; r++)
        h += (c->dir[r] & 2) != 0;
    if (!(key = malloc((4 * n + 2 + 4 * h) * sizeof *key)))
        return NULL;
    h = 0;
    hist = key + 3 * n + 2;
    col = hist + n;
    if (!(w = malloc(4 * (n + 1) * sizeof *w + n + 1))) {
        free(key);
        return NULL;
    }
    par = w;
    last = par + n + 1;
    stk = last + n + 1;
    lm = stk + n + 1;
    mk = (unsigned char *)(lm + n + 1);
    for (r = 0; r <= n; r++) {
        par[r] = NONE;
        last[r] = lm[r] = (unsigned short)r;
        mk[r] = r < n && (c->dir[r] & 1);
        if (r < n)
            hist[r] = NONE;
    }
    stk[top++] = (unsigned short)n;
    for (i = 0; i < c->len; i += c->code[i] == R_STAR ? 5 + lengths[c->code[i + 5]] : lengths[c->code[i]])
        if (c->code[i] == R_SAVE) {
            r = (s = get16(c->code + i + 1)) / 2;
            if (!(s & 1)) {
                if (par[r] == NONE)
                    par[r] = stk[top - 1];
                stk[top++] = (unsigned short)r;
            } else
                top--;
        }
    for (r = n; r-- > 0;)
        if (par[r] != NONE) {
            mk[par[r]] |= mk[r];
            if (last[r] > last[par[r]])
                last[par[r]] = last[r];
        }
    for (r = 0; r < n; r++)
        if (par[r] != NONE && mk[r])
            lm[par[r]] = last[r];
    top = 0;
    key[k++] = (unsigned short)(n << 2 | K_START);
    if (mk[n])
        stk[top++] = (unsigned short)n;
    else
        key[k++] = (unsigned short)(n << 2 | K_END);
    for (r = 0; r < n; r++) {
        if (par[r] == NONE)
            continue;
        while (top && r > lm[stk[top - 1]])
            key[k++] = (unsigned short)(stk[--top] << 2 | K_END);
        key[k++] = (unsigned short)(r << 2 | K_START);
        if (c->dir[r] & 1)
            key[k++] = (unsigned short)(r << 2 | K_SPAN);
        else if (!mk[r])
            key[k++] = (unsigned short)(r << 2 | K_END);
        else
            stk[top++] = (unsigned short)r;
        if (c->dir[r] & 2) {
            key[k++] = (unsigned short)(r << 2 | K_HIST);
            col[4 * h] = (unsigned short)(r | (mk[r + 1] ? 0x8000u : 0));
            col[4 * h + 1] = col[4 * h + 2] = col[4 * h + 3] = 0;
            hist[r] = (unsigned short)(2 * n + 2 + h);
            hist[r + 1] = (unsigned short)(2 * n + 2 + h++) | 0x8000u;
        }
    }
    while (top)
        key[k++] = (unsigned short)(stk[--top] << 2 | K_END);
    for (i = 0; i < h; i++) {
        top = (col[4 * i] & 0x7FFFu) + 1;
        for (s = k; s-- > 0;)
            if ((r = key[s] >> 2) >= top && r <= last[top]) {
                if (!col[4 * i + 2])
                    col[4 * i + 2] = (unsigned short)(s + 1);
                col[4 * i + 1] = (unsigned short)s;
            }
        for (s = 0; c->code[s] != R_SAVE || get16(c->code + s + 1) != 2 * top - 2;)
            s += c->code[s] == R_STAR ? 5 + lengths[c->code[s + 5]] : lengths[c->code[s]];
        for (s += 3;; col[4 * i + 3]++) {
            if (c->code[s] == R_RESET)
                s += 5;
            if (c->code[s] != R_SAVE || get16(c->code + s + 1) != 2 * top)
                break;
            while (c->code[s] != R_SAVE || get16(c->code + s + 1) != 2 * top + 1)
                s += c->code[s] == R_STAR ? 5 + lengths[c->code[s + 5]] : lengths[c->code[s]];
            s += 3;
        }
    }
    free(w);
    *nkey = k;
    *nhist = h;
    return key;
}

/* The number at *pp, *pp moved past its digits: -1 when there are none, 256 when past RE_DUP_MAX. */
static int number(const char **pp)
{
    int n = -1;

    while (**pp >= '0' && **pp <= '9') {
        n = (n < 0 ? 0 : n) * 10 + (*(*pp)++ - '0');
        if (n > RE_DUP_MAX)
            n = RE_DUP_MAX + 1;
    }
    return n;
}

/* The element of a bracket expression at *pp: a byte, or a collating symbol or equivalence class of
   one byte, the "C" locale's only collating elements; -1 with c->err set when it is not one. */
static int element(struct cc *c, const char **pp)
{
    const char *p = *pp, *e;
    int ch = (unsigned char)*p++;

    if (ch == '[' && (*p == '.' || *p == '=')) {
        e = strstr(p + 1, *p == '.' ? ".]" : "=]");
        if (!e)
            c->err = REG_EBRACK;
        else if (e != p + 2)
            c->err = REG_ECOLLATE;
        else
            ch = (unsigned char)p[1];
        p = e ? e + 2 : p;
    }
    *pp = p;
    return c->err ? -1 : ch;
}

/* The bracket expression at p, just past its '[', as a set into s: the pattern after its ']', or NULL
   with c->err set. A class is one of wctype's names, the "C" locale's twelve. */
static const char *bracket(struct cc *c, const char *p, unsigned char *s, int cflags)
{
    const char *start;
    char name[8];
    int neg = 0, lo, hi, i;
    wctype_t t;

    if (*p == '^') {
        neg = 1;
        p++;
    }
    for (start = p; *p != ']' || p == start; ) {
        if (!*p) {
            c->err = REG_EBRACK;
            return NULL;
        }
        if (p[0] == '[' && p[1] == ':') {
            const char *e = strstr(p + 2, ":]");

            if (!e) {
                c->err = REG_EBRACK;
                return NULL;
            }
            t = 0;
            if (e - (p + 2) < (int)sizeof name) {
                memcpy(name, p + 2, (size_t)(e - (p + 2)));
                name[e - (p + 2)] = '\0';
                t = wctype(name);
            }
            if (!t) {
                c->err = REG_ECTYPE;
                return NULL;
            }
            for (i = 0; i < 256; i++)
                if (iswctype((wint_t)i, t))
                    s[i >> 3] |= (unsigned char)(1 << (i & 7));
            p = e + 2;
            if (*p == '-' && p[1] && p[1] != ']') {
                c->err = REG_ERANGE;
                return NULL;
            }
            continue;
        }
        if ((lo = hi = element(c, &p)) < 0)
            return NULL;
        if (*p == '-' && p[1] && p[1] != ']') {
            p++;
            if (p[0] == '[' && p[1] == ':') {
                c->err = REG_ERANGE;
                return NULL;
            }
            if ((hi = element(c, &p)) < 0)
                return NULL;
            if (lo > hi) {
                c->err = REG_ERANGE;
                return NULL;
            }
        }
        for (i = lo; i <= hi; i++)
            s[i >> 3] |= (unsigned char)(1 << (i & 7));
    }
    if (cflags & REG_ICASE)
        for (i = 'a'; i <= 'z'; i++)
            if (s[i >> 3] & (1 << (i & 7)) || s[(i - 32) >> 3] & (1 << ((i - 32) & 7))) {
                s[i >> 3] |= (unsigned char)(1 << (i & 7));
                s[(i - 32) >> 3] |= (unsigned char)(1 << ((i - 32) & 7));
            }
    if (neg) {
        for (i = 0; i < 32; i++)
            s[i] = (unsigned char)~s[i];
        if (cflags & REG_NEWLINE)
            s['\n' >> 3] &= (unsigned char)~(1 << ('\n' & 7));
    }
    return p + 1;
}

int regcomp(regex_t *restrict preg, const char *restrict pattern, int cflags)
{
    struct cc c = { NULL, 0, 0, NULL, NULL, 0, 0, 0 };
    struct frame *fr = NULL, *f;
    struct __yalibc_re *re;
    const char *p = pattern;
    unsigned top = 0, cap = 0, i, q, nh, mn, mx;
    unsigned short *m, *order = NULL;
    int ere = cflags & REG_EXTENDED, ch, esc, t, mini, bref = 0;

    if (!(fr = malloc((cap = 4) * sizeof *fr)))
        c.err = REG_ESPACE;
    else {
        f = fr;
        f->start = f->branch = f->atom = 0;
        f->chain = f->rec = f->arec = NONE;
        f->num = 0;
        f->kind = A_NONE;
    }
    while (!c.err && *p) {
        f = fr + top;
        ch = (unsigned char)*p++;
        esc = 0;
        if (ch == '\\') {
            if (!*p) {
                c.err = REG_EESCAPE;
                break;
            }
            ch = (unsigned char)*p++;
            esc = 1;
        }
        t = 0;
        if (esc == !ere && strchr("()|{+?", ch))
            t = ch;
        else if (!esc && strchr(".[*^$", ch))
            t = ch;
        else if (esc && ch >= '1' && ch <= '9')
            t = 'b';
        if (!ere && (t == '*' || t == '+' || t == '?') && f->kind == A_NONE)
            t = 0;
        if (t == ')' && !top && ere)
            t = 0;
        if (!ere && t == '^' && c.len != f->branch)
            t = 0;
        if (!ere && t == '$' && *p && !(p[0] == '\\' && (p[1] == ')' || p[1] == '|')))
            t = 0;
        if (t != '*' && t != '+' && t != '?' && t != '{' && t != '|' && t != ')') {
            f->atom = (unsigned short)c.len;
            f->arec = (unsigned short)c.nrec;
        }
        switch (t) {
        case '(':
            if (!(m = realloc(c.map, (c.nsub + 2) * sizeof *m))) {
                c.err = REG_ESPACE;
                break;
            }
            c.map = m;
            records(&c, c.nrec, 1, c.len);
            m[++c.nsub] = (unsigned short)(c.nrec - 1);
            op(&c, c.len, R_SAVE, 2 * (c.nrec - 1), 0);
            if (top + 2 > cap) {
                if (!(f = realloc(fr, (cap *= 2) * sizeof *fr))) {
                    c.err = REG_ESPACE;
                    break;
                }
                fr = f;
            }
            f = fr + ++top;
            f->start = (unsigned short)(c.len - 3);
            f->branch = (unsigned short)c.len;
            f->chain = NONE;
            f->rec = (unsigned short)(c.nrec - 1);
            f->num = (unsigned short)c.nsub;
            f->kind = A_NONE;
            break;
        case ')':
            if (!top) {
                c.err = REG_EPAREN;
                break;
            }
            for (q = f->chain; q != NONE; q = i) {
                i = get16(c.code + q + 1);
                put16(c.code + q + 1, c.len - (q + 3));
            }
            op(&c, c.len, R_SAVE, 2 * f->rec + 1, 0);
            fr[top - 1].atom = f->start;
            fr[top - 1].arec = f->rec;
            fr[top - 1].kind = A_GROUP;
            top--;
            break;
        case '|':
            op(&c, f->branch, R_SPLIT, c.len - f->branch + 3, 0);
            op(&c, c.len, R_JMP, f->chain, 0);
            f->chain = (unsigned short)(c.len - 3);
            f->branch = (unsigned short)c.len;
            f->kind = A_NONE;
            break;
        case '*':
        case '+':
        case '?':
        case '{':
            if (f->kind == A_NONE || f->kind == A_ANCHOR) {
                c.err = REG_BADRPT;
                break;
            }
            mn = t == '+';
            mx = t == '?' ? 1 : __YALIBC_RE_FOREVER;
            if (t == '{') {
                int a, b;

                if (!*p) {
                    c.err = REG_EBRACE;
                    break;
                }
                a = b = number(&p);
                if (*p == ',') {
                    p++;
                    b = number(&p);
                    if (b < 0)
                        b = __YALIBC_RE_FOREVER;
                }
                if (!*p || (!ere && p[0] == '\\' && !p[1]))
                    c.err = REG_EBRACE;
                else if (a < 0 || a > RE_DUP_MAX || (b != (int)__YALIBC_RE_FOREVER && (b > RE_DUP_MAX || a > b))
                         || (ere ? *p != '}' : p[0] != '\\' || p[1] != '}'))
                    c.err = REG_BADBR;
                if (c.err)
                    break;
                p += ere ? 1 : 2;
                mn = (unsigned)a;
                mx = (unsigned)b;
            }
            mini = ere && (cflags & REG_MINIMAL);
            if (ere && *p == '?') {
                p++;
                mini = !mini;
            }
            repeat(&c, f, mn, mx, mini);
            break;
        case '.':
            op(&c, c.len, R_ANY, 0, 0);
            f->kind = A_ONE;
            break;
        case '[': {
            unsigned char *s = room(&c, c.len, 33);

            if (s) {
                memset(s, 0, 33);
                s[0] = R_SET;
                p = bracket(&c, p, s + 1, cflags);
            }
            f->kind = A_ONE;
            break;
        }
        case '^':
        case '$':
            op(&c, c.len, t == '^' ? R_BOL : R_EOL, 0, 0);
            f->kind = ere ? A_ANCHOR : A_NONE;
            break;
        case 'b':
            for (i = 1; i <= top; i++)
                if (fr[i].num == (unsigned)(ch - '0'))
                    break;
            if ((unsigned)(ch - '0') > c.nsub || i <= top) {
                c.err = REG_ESUBREG;
                break;
            }
            op(&c, c.len, R_BREF, (unsigned)(ch - '0'), 0);
            f->kind = A_MANY;
            bref = 1;
            break;
        default:
            op(&c, c.len, R_CHAR, (cflags & REG_ICASE) ? (unsigned)tolower(ch) : (unsigned)ch, 0);
            f->kind = A_ONE;
        }
    }
    if (!c.err && top)
        c.err = REG_EPAREN;
    if (!c.err) {
        for (q = fr->chain; q != NONE; q = i) {
            i = get16(c.code + q + 1);
            put16(c.code + q + 1, c.len - (q + 3));
        }
        op(&c, c.len, R_MATCH, 0, 0);
    }
    free(fr);
    if (!c.err && !(c.map || (c.map = malloc(sizeof *c.map))))
        c.err = REG_ESPACE;
    if (!c.err && !(order = keys(&c, &q, &nh)))
        c.err = REG_ESPACE;
    if (!c.err && !(re = malloc(sizeof *re))) {
        free(order);
        c.err = REG_ESPACE;
    }
    if (c.err) {
        free(c.code);
        free(c.map);
        free(c.dir);
        return c.err;
    }
    re->code = c.code;
    re->map = c.map;
    re->dir = c.dir;
    re->order = order;
    re->nkey = (unsigned short)q;
    re->hist = order + 3 * c.nrec + 2;
    re->col = re->hist + c.nrec;
    re->nhist = (unsigned short)nh;
    re->bref = (unsigned char)bref;
    re->nrec = (unsigned short)c.nrec;
    re->cflags = cflags;
    preg->re_nsub = c.nsub;
    preg->__re_prog = re;
    return 0;
}
