/* strptime: buf read by format into the fields of *tm that format's conversions name, the others left
   as they were; answers the first byte not read, or NULL when buf does not match (POSIX.1-2024
   strptime). The locale is "C": English names, full or abbreviated to three letters, either case;
   %c is "%a %b %e %H:%M:%S %Y", %x and %D "%m/%d/%y", %X and %T "%H:%M:%S", %r "%I:%M:%S %p", %R
   "%H:%M", %p AM or PM. A white-space byte of format, %n and %t skip any white space of buf, none
   included; every conversion but %% and %z skips white space before what it reads. A number has at
   most the digits of its range's largest value ({4} for %Y, {2} for %C and %y), or as many as an
   explicit width allows, which counts a sign too; leading zeros may take digits of that count. %E and
   %O are read and ignored where POSIX names them ("C" has no alternative forms) and refused
   elsewhere, as is a conversion POSIX does not name. %C and %y together make tm_year, in either
   order, %C alone the century's year 00 and %y alone 1969 to 2068 (a sign before %y's digits is
   read and leaves them the year's last two); %Y, %F or %s makes it alone. %I sets tm_hour with %p's
   half of the day, the morning without one. %s sets every field as gmtime does; %g, %G (a year of
   any width tm_year could hold), %U, %V, %W and %z are read and set nothing; %Z reads UTC or GMT and
   sets tm_isdst 0, tm_gmtoff 0 and tm_zone "UTC". */
#include <limits.h>
#include <stddef.h>
#include <string.h>
#include "__time.h"

#define SEEN_C 1
#define SEEN_Y 2
#define SEEN_I 4

struct st {
    int w;    /* the conversion's explicit width, 0 when it has none */
    int seen; /* SEEN_C, SEEN_Y and SEEN_I */
    int cent, cneg, yy, h12, pm;
    int neg;  /* the last number read had a minus sign */
};

/* Where a numeric conversion's value goes: a field of struct tm by its offset, or one of these. */
#define TO_NONE (-1)
#define TO_C (-2)
#define TO_Y (-3)
#define TO_I (-4)
#define TO_YDAY (-5)
#define TO_MON (-6)
#define TO_U (-7)

/* The conversions of one number: the specifier, its digits at most, whether a sign may come first,
   where its value goes, and its range. */
static const struct number {
    char c;
    unsigned char digits, sign;
    signed char to;
    short lo, hi;
} numbers[] = {
    { 'C', 2, 1, TO_C, -99, 99 },
    { 'd', 2, 0, offsetof(struct tm, tm_mday), 1, 31 },
    { 'e', 2, 0, offsetof(struct tm, tm_mday), 1, 31 },
    { 'g', 2, 1, TO_NONE, -99, 99 },
    { 'H', 2, 0, offsetof(struct tm, tm_hour), 0, 23 },
    { 'I', 2, 0, TO_I, 1, 12 },
    { 'j', 3, 0, TO_YDAY, 1, 366 },
    { 'm', 2, 0, TO_MON, 1, 12 },
    { 'M', 2, 0, offsetof(struct tm, tm_min), 0, 59 },
    { 'S', 2, 0, offsetof(struct tm, tm_sec), 0, 60 },
    { 'u', 1, 0, TO_U, 1, 7 },
    { 'U', 2, 0, TO_NONE, 0, 53 },
    { 'V', 2, 0, TO_NONE, 1, 53 },
    { 'w', 1, 0, offsetof(struct tm, tm_wday), 0, 6 },
    { 'W', 2, 0, TO_NONE, 0, 53 },
    { 'y', 2, 1, TO_Y, -99, 99 },
};

static int space(int c)
{
    return c == ' ' || (c >= '\t' && c <= '\r');
}

static const char *skip(const char *s)
{
    while (space((unsigned char)*s))
        s++;
    return s;
}

static int digit(int c)
{
    return c >= '0' && c <= '9';
}

static int fold(int c)
{
    return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c;
}

/* How many bytes of s match w from its start, case ignored. */
static int same(const char *s, const char *w)
{
    int k = 0;

    while (w[k] && fold((unsigned char)s[k]) == fold((unsigned char)w[k]))
        k++;
    return k;
}

/* A decimal number at *sp after white space, with a '+' or '-' before it when sign, of at least one
   and at most w digits (st->w when the conversion has a width, the sign then counted): stored in *v
   and *sp moved past it when it is from lo to hi, and 0 answered; -1 otherwise. */
static int num(struct st *st, const char **sp, int w, int sign, long lo, long hi, long *v)
{
    const char *s = skip(*sp);
    unsigned long a = 0;
    int n = 0, neg = 0;

    if (st->w)
        w = st->w;
    if (sign && (*s == '+' || *s == '-')) {
        neg = *s++ == '-';
        if (st->w)
            w--;
    }
    for (; n < w && digit(*s); n++) {
        if (a > 214748363UL)
            return -1;
        a = a * 10 + (unsigned)(*s++ - '0');
    }
    *v = neg ? -(long)a : (long)a;
    if (!n || *v < lo || *v > hi)
        return -1;
    st->neg = neg;
    *sp = s;
    return 0;
}

/* A year of any width tm_year holds, as %F's and %G's are. */
static int year(struct st *st, const char **sp, long *v)
{
    return num(st, sp, 10, 1, INT_MIN + 1900L, INT_MAX, v);
}

/* One of count names from __yalibc_time_names[first], whole or its first three letters, its index in
   *field. */
static const char *name(const char *s, int first, int count, int *field)
{
    int i, k;

    s = skip(s);
    for (i = 0; i < count; i++) {
        const char *n = __yalibc_time_names[first + i];

        k = same(s, n);
        if (!n[k] || k >= 3) {
            *field = i;
            return s + (n[k] ? 3 : k);
        }
    }
    return NULL;
}

/* %F: %Y of any width, '-', %m, '-' and %d, all of them within the width's r bytes when there is one. */
static const char *convert_f(const char *s, struct tm *tm, struct st *st)
{
    int r = st->w ? st->w : INT_MAX;
    const char *b = s = skip(s);
    long y, m, d;

    st->w = r;
    if (year(st, &s, &y))
        return NULL;
    r -= (int)(s - b);
    if (r < 2 || *s++ != '-')
        return NULL;
    b = s;
    st->w = --r < 2 ? r : 2;
    if (num(st, &s, 0, 0, 1, 12, &m))
        return NULL;
    r -= (int)(s - b);
    if (r < 2 || *s++ != '-')
        return NULL;
    st->w = --r < 2 ? r : 2;
    if (num(st, &s, 0, 0, 1, 31, &d))
        return NULL;
    tm->tm_year = (int)(y - 1900);
    tm->tm_mon = (int)m - 1;
    tm->tm_mday = (int)d;
    st->seen &= ~(SEEN_C | SEEN_Y);
    return s;
}

/* %s: seconds since the epoch, every field set from them as gmtime sets it. */
static const char *convert_s(const char *s, struct tm *tm, struct st *st)
{
    long long t = 0;
    int n = 0;

    for (s = skip(s); digit(*s) && n < 18; n++)
        t = t * 10 + (*s++ - '0');
    if (!n || digit(*s) || __yalibc_tm(t, tm))
        return NULL;
    st->seen &= ~(SEEN_C | SEEN_Y);
    return s;
}

static const char *conv(const char *s, const char *f, struct tm *tm, struct st *st)
{
    const struct number *d;
    int c, w, mod;
    long v;

    while ((c = (unsigned char)*f++) != 0) {
        if (space(c)) {
            s = skip(s);
            continue;
        }
        if (c != '%') {
            if (*s != c)
                return NULL;
            s++;
            continue;
        }
        while (*f == '0' || *f == '+')
            f++;
        for (w = 0; digit(*f); f++)
            if (w < 1000)
                w = w * 10 + (*f - '0');
        mod = *f == 'E' || *f == 'O' ? *f++ : 0;
        c = (unsigned char)*f++;
        if (!c || (mod && !strchr(mod == 'E' ? "cCxXyY" : "bBdehHImMSUVwWy", c)))
            return NULL;
        st->w = w;
        for (d = numbers; d < numbers + sizeof numbers / sizeof numbers[0]; d++)
            if (d->c == c)
                break;
        if (d < numbers + sizeof numbers / sizeof numbers[0]) {
            if (num(st, &s, d->digits, d->sign, d->lo, d->hi, &v))
                return NULL;
            switch (d->to) {
            case TO_NONE:
                break;
            case TO_C:
                st->cent = (int)(v < 0 ? -v : v);
                st->cneg = st->neg;
                st->seen |= SEEN_C;
                break;
            case TO_Y:
                st->yy = (int)(v < 0 ? -v : v);
                st->seen |= SEEN_Y;
                break;
            case TO_I:
                st->h12 = (int)v;
                st->seen |= SEEN_I;
                break;
            case TO_YDAY:
                tm->tm_yday = (int)v - 1;
                break;
            case TO_MON:
                tm->tm_mon = (int)v - 1;
                break;
            case TO_U:
                tm->tm_wday = (int)v % 7;
                break;
            default:
                *(int *)((char *)tm + d->to) = (int)v;
            }
            continue;
        }
        switch (c) {
        case 'a':
        case 'A':
            s = name(s, 0, 7, &tm->tm_wday);
            break;
        case 'b':
        case 'B':
        case 'h':
            s = name(s, 7, 12, &tm->tm_mon);
            break;
        case 'c':
            s = conv(s, "%a %b %e %H:%M:%S %Y", tm, st);
            break;
        case 'D':
        case 'x':
            s = conv(s, "%m/%d/%y", tm, st);
            break;
        case 'F':
            s = convert_f(s, tm, st);
            break;
        case 'G':
            if (year(st, &s, &v))
                return NULL;
            break;
        case 'n':
        case 't':
            s = skip(s);
            break;
        case 'p':
            s = skip(s);
            if (same(s, "AM") == 2)
                st->pm = 0;
            else if (same(s, "PM") == 2)
                st->pm = 1;
            else
                return NULL;
            s += 2;
            break;
        case 'r':
            s = conv(s, "%I:%M:%S %p", tm, st);
            break;
        case 'R':
            s = conv(s, "%H:%M", tm, st);
            break;
        case 's':
            s = convert_s(s, tm, st);
            break;
        case 'T':
        case 'X':
            s = conv(s, "%H:%M:%S", tm, st);
            break;
        case 'Y':
            if (num(st, &s, 4, 1, INT_MIN + 1900L, INT_MAX, &v))
                return NULL;
            tm->tm_year = (int)v - 1900;
            st->seen &= ~(SEEN_C | SEEN_Y);
            break;
        case 'z':
            if ((*s != '+' && *s != '-') || !digit(s[1]) || !digit(s[2]) || !digit(s[3]) || !digit(s[4]) || s[3] > '5')
                return NULL;
            s += 5;
            break;
        case 'Z':
            s = skip(s);
            if (same(s, "UTC") != 3 && same(s, "GMT") != 3)
                return NULL;
            tm->tm_isdst = 0;
            tm->tm_gmtoff = 0;
            tm->tm_zone = "UTC";
            s += 3;
            break;
        case '%':
            if (*s != '%')
                return NULL;
            s++;
            break;
        default:
            return NULL;
        }
        if (!s)
            return NULL;
    }
    return s;
}

char *strptime(const char *restrict buf, const char *restrict format, struct tm *restrict tm)
{
    struct st st;
    const char *s;
    int y;

    memset(&st, 0, sizeof st);
    if (!(s = conv(buf, format, tm, &st)))
        return NULL;
    if (st.seen & (SEEN_C | SEEN_Y)) {
        y = st.seen & SEEN_Y ? st.yy : 0;
        if (st.seen & SEEN_C)
            y = st.cneg ? -(st.cent * 100 + y) : st.cent * 100 + y;
        else
            y += y < 69 ? 2000 : 1900;
        tm->tm_year = y - 1900;
    }
    if (st.seen & SEEN_I)
        tm->tm_hour = st.h12 % 12 + (st.pm ? 12 : 0);
    return (char *)s;
}
