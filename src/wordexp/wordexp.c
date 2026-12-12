/* wordexp: the words of a string expanded as a shell expands a command's words (POSIX.1-2024 wordexp,
   docs/libc.md § Directories), left at pwordexp->we_wordv, a null pointer after the last, we_wordc
   counting them, each and the array from malloc, for wordfree. There is no shell here; the expansions
   are this function's own:

   quoting      a backslash makes the next character itself (and with a newline is nothing); '...'
                holds every character as itself; "..." holds all but $, ` and a backslash before
                $ ` " \ or a newline. Quoted characters are never split or matched as a pattern.
   tilde        a word starting with an unquoted ~ alone or before a slash takes HOME's value, where
                HOME is set. ~name is left as written.
   parameters   $name, ${name}, ${#name}, ${name-word} ${name=word} ${name?word} ${name+word} and their
                forms with a colon, ${name%word} ${name%%word} ${name#word} ${name##word}; a parameter
                is a variable of the environment, and = sets one (setenv). $# and $? are 0; every
                other special or positional parameter is unset. ${name?word} of an unset name fails
                with WRDE_BADVAL, as does any unset name under WRDE_UNDEF. A $ before anything else
                is itself.
   fields       the result of an unquoted expansion is split at IFS's characters (space, tab and
                newline where IFS is unset; never where it is empty), white space running together.
                Unquoted blanks of the string separate words.
   path names   a field holding an unquoted * ? or [ is handed to glob, and its matches, sorted, take
                its place; with no match it stays, its quotes removed.
   commands     $(...), $((...)) and `...` cannot be run or computed: WRDE_CMDSUB, whether or not
                WRDE_NOCMD is set.

   An unquoted newline | & ; < > ( ) { or } is WRDE_BADCHAR; a quote or a ${ left open, or a
   parameter form that is none of the above, is WRDE_SYNTAX. flags: WRDE_DOOFFS leaves we_offs null
   pointers first; WRDE_APPEND adds to what an earlier call left; WRDE_REUSE frees what an earlier
   call left first; WRDE_SHOWERR changes nothing, nothing being written.

   Answers 0, or one of those, or WRDE_NOSPACE where memory ran out; pwordexp is changed only on
   success, and on WRDE_NOSPACE to hold the words made until then (none, where even that fails). */
#include <wordexp.h>
#include <ctype.h>
#include <fnmatch.h>
#include <glob.h>
#include <stdlib.h>
#include <string.h>

/* The field being built, in the form of a pattern: an unquoted * ? [ as itself, a quoted one and a
   backslash after a backslash. has: the field is there though empty, by a quote. off: counts the
   words being read past, where nothing is made. sub: a ${ } word is being made, not a field. ws: the
   last field was ended by IFS white space. Then the words made. */
struct state {
    char *buf;
    size_t len, cap;
    int has, magic, off, sub, ws, flags;
    const char *ifs;
    char **v;
    size_t n;
};

static int scan(struct state *s, const char **pp, int stop, int quoted);

static int push(struct state *s, char c)
{
    char *grown;

    if (s->len == s->cap) {
        if (!(grown = realloc(s->buf, s->cap ? s->cap * 2 : 16)))
            return WRDE_NOSPACE;
        s->buf = grown;
        s->cap = s->cap ? s->cap * 2 : 16;
    }
    s->buf[s->len++] = c;
    return 0;
}

static int put(struct state *s, char c, int quoted)
{
    if (s->off)
        return 0;
    s->ws = 0;
    if (c == '*' || c == '?' || c == '[' || c == '\\') {
        if (!quoted)
            s->magic = 1;
        else if (push(s, '\\'))
            return WRDE_NOSPACE;
    }
    return push(s, c);
}

/* A pattern's backslashes removed, leaving the characters they stood before. */
static void plain(char *p)
{
    char *q = p;

    for (; *p; p++) {
        if (*p == '\\' && p[1])
            p++;
        *q++ = *p;
    }
    *q = '\0';
}

static int keep(struct state *s, const char *word)
{
    char **v = realloc(s->v, (s->n + 1) * sizeof *v);

    if (!v)
        return WRDE_NOSPACE;
    s->v = v;
    if (!(v[s->n] = strdup(word)))
        return WRDE_NOSPACE;
    s->n++;
    return 0;
}

/* The field ends and becomes a word, or the path names it matches; an empty one that no quote made
   is nothing unless force says a delimiter stood there. */
static int field_end(struct state *s, int force)
{
    glob_t g;
    size_t i;
    int r = 0, m = GLOB_NOMATCH;

    if (s->off || (!s->len && !s->has && !force))
        return 0;
    if (push(s, '\0'))
        return WRDE_NOSPACE;
    if (s->magic) {
        m = glob(s->buf, 0, 0, &g);
        for (i = 0; !m && !r && i < g.gl_pathc; i++)
            r = keep(s, g.gl_pathv[i]);
        globfree(&g);
        if (m == GLOB_NOSPACE)
            r = WRDE_NOSPACE;
    }
    if (m && !r) {
        plain(s->buf);
        r = keep(s, s->buf);
    }
    s->len = 0;
    s->has = s->magic = s->ws = 0;
    return r;
}

/* An expansion's value joins the field: quoted, as itself; otherwise split at IFS's characters. */
static int text(struct state *s, const char *v, int quoted)
{
    int r = 0;
    char c;

    if (s->off)
        return 0;
    while (!r && (c = *v++)) {
        if (quoted || s->sub || !strchr(s->ifs, c))
            r = put(s, c, quoted || c == '\\');
        else if (c == ' ' || c == '\t' || c == '\n') {
            if (s->len || s->has) {
                r = field_end(s, 0);
                s->ws = 1;
            }
        } else if (s->ws)
            s->ws = 0;
        else
            r = field_end(s, 1);
    }
    return r;
}

/* The word of a ${ } form up to its closing brace, made apart as a pattern from malloc. */
static int word(struct state *s, const char **pp, char **out)
{
    struct state t = *s;
    int r;

    t.buf = 0;
    t.len = t.cap = 0;
    t.sub = 1;
    r = scan(&t, pp, '}', 0);
    if (!r)
        r = push(&t, '\0');
    if (r)
        free(t.buf);
    else
        *out = t.buf;
    return r;
}

/* The word of a ${ } form read past. */
static int pass(struct state *s, const char **pp, int quoted)
{
    int r;

    s->off++;
    r = scan(s, pp, '}', quoted);
    s->off--;
    return r;
}

/* A parameter expansion, *pp after its $. */
static int param(struct state *s, const char **pp, int quoted)
{
    const char *p = *pp, *name, *v;
    char *key = 0, *pat = 0, *cut, num[12], op = 0, c;
    size_t n, i, len;
    int brace = *p == '{', count = 0, colon = 0, twice = 0, r, take, special;

    if (*p == '(')
        return WRDE_CMDSUB;
    if (brace && *++p == '#' && p[1] != '}' && !strchr(":-=?+%", p[1])) {
        count = 1;
        p++;
    }
    name = p;
    if (isalpha((unsigned char)*p) || *p == '_')
        while (isalnum((unsigned char)*p) || *p == '_')
            p++;
    else if (isdigit((unsigned char)*p))
        do
            p++;
        while (brace && isdigit((unsigned char)*p));
    else if (*p && strchr("@*#?-$!", *p))
        p++;
    n = (size_t)(p - name);
    if (!n) {
        if (brace)
            return WRDE_SYNTAX;
        return put(s, '$', 1);
    }
    special = !(isalpha((unsigned char)*name) || *name == '_');
    if (brace) {
        if (*p == ':') {
            colon = 1;
            p++;
        }
        op = *p;
        if (!op || !strchr(colon ? "-=?+" : "-=?+%#}", op) || (count && op != '}'))
            return WRDE_SYNTAX;
        p++;
        if ((op == '%' || op == '#') && *p == op) {
            twice = 1;
            p++;
        }
        if (op == '}')
            op = 0;
    }
    *pp = p;
    if (s->off)
        return op ? scan(s, pp, '}', quoted) : 0;
    if (special)
        v = n == 1 && (*name == '#' || *name == '?') ? "0" : 0;
    else {
        if (!(key = strndup(name, n)))
            return WRDE_NOSPACE;
        v = getenv(key);
    }
    take = !v || (colon && !*v);
    switch (op) {
    case '+':
        take = !take;
        /* fall through */
    case '-':
        if (take)
            r = scan(s, pp, '}', quoted);
        else if (!(r = pass(s, pp, quoted)) && op == '-')
            r = text(s, v, quoted);
        break;
    case '=':
    case '?':
        if (!take) {
            if (!(r = pass(s, pp, quoted)))
                r = text(s, v, quoted);
        } else if (op == '?' || special) {
            if (!(r = pass(s, pp, quoted)))
                r = op == '?' ? WRDE_BADVAL : WRDE_SYNTAX;
        } else if (!(r = word(s, pp, &pat))) {
            plain(pat);
            r = setenv(key, pat, 1) == -1 ? WRDE_NOSPACE : text(s, pat, quoted);
        }
        break;
    case '%':
    case '#':
        if ((r = word(s, pp, &pat)))
            break;
        if (!v) {
            if (s->flags & WRDE_UNDEF) {
                r = WRDE_BADVAL;
                break;
            }
            v = "";
        }
        if (!(cut = strdup(v))) {
            r = WRDE_NOSPACE;
            break;
        }
        len = strlen(cut);
        if (op == '#') {
            /* The shortest prefix that matches, or with ## the longest, goes. */
            for (i = twice ? len : 0;; twice ? i-- : i++) {
                c = cut[i];
                cut[i] = '\0';
                r = fnmatch(pat, cut, 0);
                cut[i] = c;
                if (!r || i == (twice ? 0 : len))
                    break;
            }
            r = text(s, r ? cut : cut + i, quoted);
        } else {
            /* The shortest suffix that matches, or with %% the longest, goes. */
            for (i = twice ? 0 : len;; twice ? i++ : i--) {
                r = fnmatch(pat, cut + i, 0);
                if (!r || i == (twice ? len : 0))
                    break;
            }
            if (!r)
                cut[i] = '\0';
            r = text(s, cut, quoted);
        }
        free(cut);
        break;
    default:
        if (!v) {
            if (s->flags & WRDE_UNDEF) {
                r = WRDE_BADVAL;
                break;
            }
            v = "";
        }
        if (count) {
            len = strlen(v);
            i = sizeof num - 1;
            num[i] = '\0';
            do
                num[--i] = (char)('0' + len % 10);
            while (len /= 10);
            v = num + i;
        }
        r = text(s, v, quoted);
    }
    free(key);
    free(pat);
    return r;
}

/* The string read from *pp up to stop — its end, a closing double quote or a closing brace — each
   part joining the field; quoted inside double quotes. */
static int scan(struct state *s, const char **pp, int stop, int quoted)
{
    const char *p = *pp, *h;
    int r = 0, start = stop != '"';
    char c;

    while (!r) {
        c = *p;
        if (c == stop) {
            if (c)
                p++;
            break;
        }
        if (!c) {
            r = WRDE_SYNTAX;
            break;
        }
        p++;
        if (c == '\\') {
            c = *p;
            if (c == '\n')
                p++;
            else if (!c || (quoted && c != stop && !strchr("$`\"\\", c)))
                r = put(s, '\\', 1);
            else {
                r = put(s, c, 1);
                p++;
            }
        } else if (c == '$')
            r = param(s, &p, quoted);
        else if (c == '`')
            r = WRDE_CMDSUB;
        else if (c == '"') {
            if (!s->off)
                s->has = 1;
            r = scan(s, &p, '"', 1);
        } else if (quoted)
            r = put(s, c, 1);
        else if (c == '\'') {
            if (!(h = strchr(p, '\'')))
                r = WRDE_SYNTAX;
            else {
                if (!s->off)
                    s->has = 1;
                while (!r && p < h)
                    r = put(s, *p++, 1);
                p = h + 1;
            }
        } else if (c == ' ' || c == '\t') {
            if (s->sub)
                r = put(s, c, 1);
            else {
                r = field_end(s, 0);
                start = 1;
                continue;
            }
        } else if (strchr("|&;<>(){}\n", c))
            r = WRDE_BADCHAR;
        else if (c == '~' && start && (!*p || *p == '/' || *p == ' ' || *p == '\t' || *p == stop) && (h = getenv("HOME"))) {
            if (!s->off)
                s->has = 1;
            r = text(s, h, 1);
        } else
            r = put(s, c, 0);
        start = 0;
    }
    *pp = p;
    return r;
}

/* The words made join pwordexp's, or are freed. */
static int commit(struct state *s, wordexp_t *w, int flags, int give)
{
    int append = flags & WRDE_APPEND && w->we_wordv;
    size_t offs = append ? w->__we_reserved : flags & WRDE_DOOFFS ? w->we_offs : 0;
    size_t old = append ? w->we_wordc : 0, i;
    char **v = give ? realloc(append ? w->we_wordv : 0, (offs + old + s->n + 1) * sizeof *v) : 0;

    if (v) {
        if (!append)
            for (i = 0; i < offs; i++)
                v[i] = 0;
        for (i = 0; i < s->n; i++)
            v[offs + old + i] = s->v[i];
        v[offs + old + s->n] = 0;
        w->we_wordv = v;
        w->we_wordc = old + s->n;
        w->__we_reserved = offs;
    } else
        for (i = 0; i < s->n; i++)
            free(s->v[i]);
    free(s->v);
    return !v;
}

int wordexp(const char *restrict words, wordexp_t *restrict w, int flags)
{
    struct state s;
    const char *p = words;
    int r;

    if (flags & WRDE_REUSE)
        wordfree(w);
    memset(&s, 0, sizeof s);
    s.flags = flags;
    if (!(s.ifs = getenv("IFS")))
        s.ifs = " \t\n";
    r = scan(&s, &p, 0, 0);
    if (!r)
        r = field_end(&s, 0);
    free(s.buf);
    if (commit(&s, w, flags, !r || r == WRDE_NOSPACE) && (!r || r == WRDE_NOSPACE)) {
        r = WRDE_NOSPACE;
        if (!(flags & WRDE_APPEND)) {
            w->we_wordc = 0;
            w->we_wordv = 0;
        }
    }
    return r;
}
