// EXAMPLE 3 of C99 §7.19.6.2p21–p22: the counts 3, 2, 0, 3, 0 and EOF, `100e` failing to match `%f`.
#include "test.h"
#include "scan_prelude.h"
int main(void) {
    int count;
    float quant = 0;
    char units[21] = "", item[21] = "";
    do {
        count = fscanf(stdin, "%f%20s of %20s", &quant, units, item);
        fscanf(stdin, "%*[^\n]");
        pd(count); printf("%g ", quant); ps(units); ps(" "); ps(item); nl();
    } while (!feof(stdin) && !ferror(stdin));
    return 0;
}
