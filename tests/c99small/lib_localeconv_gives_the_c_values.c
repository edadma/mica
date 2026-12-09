// What `localeconv` gives a unit: "." and nine empty strings, fourteen char members at the unit's
// CHAR_MAX, the same structure on each call, through the macro and the function alike (C99 §7.11.2.1).
#include "test.h"
#include <locale.h>
#include <limits.h>
static int at_max(const struct lconv *lc) {
    return (lc->frac_digits == CHAR_MAX) + (lc->p_cs_precedes == CHAR_MAX) + (lc->n_cs_precedes == CHAR_MAX) +
        (lc->p_sep_by_space == CHAR_MAX) + (lc->n_sep_by_space == CHAR_MAX) + (lc->p_sign_posn == CHAR_MAX) +
        (lc->n_sign_posn == CHAR_MAX) + (lc->int_frac_digits == CHAR_MAX) + (lc->int_p_cs_precedes == CHAR_MAX) +
        (lc->int_n_cs_precedes == CHAR_MAX) + (lc->int_p_sep_by_space == CHAR_MAX) + (lc->int_n_sep_by_space == CHAR_MAX) +
        (lc->int_p_sign_posn == CHAR_MAX) + (lc->int_n_sign_posn == CHAR_MAX);
}
int main(void) {
    struct lconv *lc = localeconv();
    ps(lc->decimal_point); pu(strlen(lc->decimal_point));
    pu(strlen(lc->thousands_sep) + strlen(lc->grouping) + strlen(lc->mon_decimal_point) + strlen(lc->mon_thousands_sep) +
        strlen(lc->mon_grouping) + strlen(lc->positive_sign) + strlen(lc->negative_sign) + strlen(lc->currency_symbol) +
        strlen(lc->int_curr_symbol));
    pd(at_max(lc)); pd(lc == localeconv()); pd(sizeof(struct lconv)); pd(at_max((localeconv)()));
    nl();
    return 0;
}
