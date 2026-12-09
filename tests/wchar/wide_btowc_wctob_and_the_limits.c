// `btowc` answers a byte below 0x80 as itself and WEOF for EOF and every byte from 0x80 up; `wctob`
// answers EOF for any wide character from 0x80 up and WEOF. WEOF is 0xFFFF, usable in `#if`;
// WCHAR_MIN and WCHAR_MAX are 0 and 65535; `wchar_t` is two bytes (C99 §7.24.6.1).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    pu(btowc('a')); pu(btowc(0)); pu(btowc(0x7F)); pu(btowc(0x80)); pu(btowc(0xFF)); pu(btowc(EOF)); pd(btowc(EOF) == WEOF);
    pd(wctob('a')); pd(wctob(0x7F)); pd(wctob(0x80)); pd(wctob(0xE9)); pd(wctob(L'€')); pd(wctob(WEOF)); pd(wctob(0)); nl();
    pu(WEOF); pu(WCHAR_MIN); pu(WCHAR_MAX); pd(sizeof(wchar_t)); pd(sizeof(wint_t) == sizeof(int));
#if WEOF == 0xFFFF
    pd(1);
#endif
    nl();
    return 0;
}
