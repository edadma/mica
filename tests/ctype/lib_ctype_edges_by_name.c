// The edges by name, so a sweep that went wrong in step with its expected line would still be caught.
#include "test.h"
int main(void) {
    pd(!!isalpha('@')); pd(!!isalpha('[')); pd(!!isalpha('`')); pd(!!isalpha('{')); pd(!!isalpha(0xC1));
    pd(!!isdigit('/')); pd(!!isdigit(':')); pd(!!isxdigit('G')); pd(!!isxdigit('g')); pd(!!isxdigit('f'));
    pd(!!isspace('\v')); pd(!!isspace('\f')); pd(!!isspace(8)); pd(!!isspace(14)); pd(!!isspace(0xA0));
    pd(!!ispunct(' ')); pd(!!ispunct('~')); pd(!!ispunct(127)); pd(!!ispunct('!'));
    nl();
    pd(toupper(EOF)); pd(tolower(EOF)); pd(toupper('a')); pd(toupper('z')); pd(toupper('{')); pd(toupper(0xE9));
    pd(tolower('A')); pd(tolower('Z')); pd(tolower('@')); pd(tolower(0xC9));
    nl();
    return 0;
}
