/* stdatomic.h declares only its own names (C17 §7.1.3): the types its atomic types are made of are
   written in, so a program including it alone may use size_t, ptrdiff_t, wchar_t, char16_t,
   char32_t, intptr_t, int_least32_t and the rest as its own names. printf is declared here, as
   §7.1.4p2 lets a program declare a library function, since stdio.h would bring size_t. */
#include <stdatomic.h>

int printf(const char *format, ...);

int size_t = 1, ptrdiff_t = 2, wchar_t = 3, char16_t = 4, char32_t = 5, intptr_t = 6, uintptr_t = 7,
    int_least32_t = 8, uint_fast16_t = 9, intmax_t = 10, NULL = 11, INT32_MAX = 12, mbstate_t = 13;

int main(void)
{
    atomic_size_t s = ATOMIC_VAR_INIT(0);

    atomic_fetch_add(&s, size_t + ptrdiff_t + wchar_t + char16_t + char32_t + intptr_t + uintptr_t +
        int_least32_t + uint_fast16_t + intmax_t + NULL + INT32_MAX + mbstate_t);
    printf("%d %d\n", (int)atomic_load(&s), (int)sizeof(atomic_size_t));
    return 0;
}
