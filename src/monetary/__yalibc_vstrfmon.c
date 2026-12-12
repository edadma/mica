/* __yalibc_vstrfmon: strfmon's work (POSIX.1-2024 strfmon). The format's ordinary characters are
   copied; %% is a '%'; a conversion is

       % [=f ^ + ( ! -]... [width] [#left] [.right] i|n

   and takes a double. In the C locale i and n are alike: there is no currency symbol (so ! changes
   nothing), no grouping (so ^ changes nothing), the radix character is '.', and a negative value
   has '-' before it, a positive one nothing — which is also what + asks for. ( puts a negative value
   in parentheses instead. The value is rounded to `right` digits after the radix character, 2 where
   .right is not given (the C locale's frac_digits says "unavailable"), and none, with no radix
   character, for .0. #left fills the digits before the radix character up to `left` with the fill
   character of =f, a space by default, and then gives a positive value a space wherever a negative
   one has its '-' or its parentheses, so that both take the same columns. The whole is put at the
   right of `width` columns, at the left for -, padded with spaces.

   Answers the bytes written but the NUL; -1 with errno E2BIG, the contents of s indeterminate,
   where they and the NUL exceed maxsize; -1 with errno EINVAL for a conversion that is none of the
   above. */
#include <errno.h>
#include <stdio.h>
#include "__monetary.h"

/* The decimal number at *p, which it moves past; 0 where there is none. */
static size_t number(const char **p)
{
    size_t n = 0;

    for (; **p >= '0' && **p <= '9'; ++*p)
        n = n * 10 + (size_t)(**p - '0');
    return n;
}

ssize_t __yalibc_vstrfmon(char *restrict s, size_t maxsize, const char *restrict form, va_list ap)
{
    const char *format = form;
    size_t pos = 0;

    if (!maxsize)
        goto big;
    while (*format) {
        size_t width, left = 0, right = 2, pad, field, total, i;
        int paren = 0, at_left = 0, aligned = 0, negative, pre, post, digits, whole;
        char fill = ' ';
        double v;

        if (*format != '%' || *++format == '%') {
            if (maxsize - pos <= 1)
                goto big;
            s[pos++] = *format++;
            continue;
        }
        for (;; format++) {
            if (*format == '=') {
                if (!format[1])
                    goto bad;
                fill = *++format;
            } else if (*format == '(')
                paren = 1;
            else if (*format == '-')
                at_left = 1;
            else if (*format != '^' && *format != '+' && *format != '!')
                break;
        }
        width = number(&format);
        if (*format == '#') {
            format++;
            left = number(&format);
            aligned = 1;
        }
        if (*format == '.') {
            format++;
            right = number(&format);
        }
        if (*format != 'i' && *format != 'n')
            goto bad;
        format++;
        v = va_arg(ap, double);
        negative = v < 0;
        if (negative)
            v = -v;
        digits = snprintf(NULL, 0, "%.*f", (int)right, v);
        whole = digits - (right ? (int)right + 1 : 0);
        pad = left > (size_t)whole ? left - (size_t)whole : 0;
        pre = negative || aligned;
        post = paren && pre;
        field = (size_t)pre + pad + (size_t)digits + (size_t)post;
        total = field < width ? width : field;
        if (maxsize - pos <= total)
            goto big;
        if (!at_left)
            for (i = field; i < total; i++)
                s[pos++] = ' ';
        if (pre)
            s[pos++] = !negative ? ' ' : paren ? '(' : '-';
        for (i = 0; i < pad; i++)
            s[pos++] = fill;
        snprintf(s + pos, (size_t)digits + 1, "%.*f", (int)right, v);
        pos += (size_t)digits;
        if (post)
            s[pos++] = negative ? ')' : ' ';
        if (at_left)
            for (i = field; i < total; i++)
                s[pos++] = ' ';
    }
    s[pos] = 0;
    return (ssize_t)pos;
big:
    errno = E2BIG;
    return -1;
bad:
    errno = EINVAL;
    return -1;
}
