// The four classes partition the ASCII range as C99 §7.4p3 says: every character is a control or a
// printing one, never both, and the graphic ones are the printing ones but space.
#include "test.h"
int main(void) {
    int c, cntrl_and_print = 0, neither = 0, graph_not_print = 0;
    for (c = 0; c < 128; c++) {
        cntrl_and_print += iscntrl(c) && isprint(c);
        neither += !iscntrl(c) && !isprint(c);
        graph_not_print += isgraph(c) && !isprint(c);
    }
    pd(cntrl_and_print); pd(neither); pd(graph_not_print); nl();
    pd(!!isblank(' ')); pd(!!isblank('\t')); pd(!!isblank('\v')); pd(!!isblank('\n')); pd(!!isblank(EOF)); pd(!!isblank(0xA0));
    pd(!!iscntrl('\0')); pd(!!iscntrl(31)); pd(!!iscntrl(127)); pd(!!iscntrl(EOF)); pd(!!iscntrl(-128)); pd(!!iscntrl(0x80));
    pd(!!isprint(' ')); pd(!!isprint('~')); pd(!!isprint(127)); pd(!!isprint(EOF)); pd(!!isgraph(' ')); pd(!!isgraph('!'));
    pd(!!isgraph(0xA1)); pd(!!isprint((char)0xE9)); nl();
    return 0;
}
