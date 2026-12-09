// A character cut anywhere is (size_t)-2, the state keeping it, and the call that completes it answers
// the bytes it took; n of 0 is (size_t)-2 too. A byte that cannot continue the character kept is
// EILSEQ across calls as within one — E0 then 9F an overlong, ED then A0 a surrogate — and leaves the
// initial state. A null s is a null character: 0 from the initial state, EILSEQ in a character. With a
// null state `mbrtowc` and `mbrlen` each keep their own (C99 §7.24.6.3.1-2).
#include "test.h"
#include "wchar_prelude.h"
int main(void) {
    mbstate_t st;
    wchar_t wc = 0;
    const char *e = "\xe2\x82\xac";
    memset(&st, 0, sizeof st);
    pd(mbsinit(&st)); pd(mbsinit(NULL));
    pz(mbrtowc(&wc, e, 1, &st)); pd(mbsinit(&st)); pz(mbrtowc(&wc, e + 1, 1, &st)); pd(mbsinit(&st)); pz(mbrtowc(&wc, e + 2, 1, &st)); pu(wc); pd(mbsinit(&st)); nl();
    wc = 0; pz(mbrtowc(&wc, e, 2, &st)); pz(mbrtowc(&wc, e + 2, 5, &st)); pu(wc); pz(mbrtowc(&wc, e, 0, &st)); pd(mbsinit(&st)); nl();
    pz(mbrtowc(NULL, "\xe0", 1, &st)); errno = 0; pz(mbrtowc(&wc, "\x9f\x80", 2, &st)); pd(errno == EILSEQ); pd(mbsinit(&st));
    pz(mbrtowc(NULL, "\xed", 1, &st)); pz(mbrtowc(&wc, "\xa0", 1, &st)); pz(mbrtowc(NULL, "\xc3", 1, &st)); pz(mbrtowc(&wc, "A", 1, &st)); nl();
    pz(mbrtowc(&wc, NULL, 0, &st)); pz(mbrtowc(NULL, "\xc3", 1, &st)); pz(mbrtowc(&wc, NULL, 0, &st)); pd(mbsinit(&st));
    pz(mbrtowc(NULL, "\xe2", 1, NULL)); pz(mbrlen("\xe2\x82", 2, NULL)); pz(mbrtowc(&wc, "\x82\xac", 2, NULL)); pu(wc); pz(mbrlen("\xac", 1, NULL));
    pz(mbrlen("\xc3\xa9", 2, &st)); nl();
    return 0;
}
