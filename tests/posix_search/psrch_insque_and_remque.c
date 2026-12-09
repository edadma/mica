// insque with a null pred starts a linear queue, both pointers null; it puts an element just after its
// pred, in a linear queue and a circular one; remque joins the neighbours, at the head, in the middle
// and at the tail, and of a lone element changes nothing (POSIX.1-2024 insque, remque).
#include "test.h"
#include "posix_prelude.h"
#include <search.h>
struct el { struct el *f, *b; char c; };
static void fwd(struct el *e) { for (; e; e = e->f) putchar(e->c); putchar(' '); }
static void back(struct el *e) { for (; e; e = e->b) putchar(e->c); putchar(' '); }
int main(void) {
    struct el a = { 0, 0, 'a' }, b = { 0, 0, 'b' }, c = { 0, 0, 'c' }, d = { 0, 0, 'd' }, x, y = { 0, 0, 'y' }, z = { 0, 0, 'z' };
    a.f = &b; a.b = &c; insque(&a, NULL); pd(a.f == NULL); pd(a.b == NULL);
    insque(&b, &a); insque(&c, &a); insque(&d, &b); fwd(&a); back(&d); nl();
    remque(&c); fwd(&a); back(&d); remque(&a); fwd(&b); pd(b.b == NULL); remque(&d); fwd(&b); pd(b.f == NULL); remque(&b); pd(b.f == NULL && b.b == NULL); nl();
    x.c = 'x'; x.f = x.b = &x; insque(&y, &x); insque(&z, &y);
    pd(x.f == &y && y.f == &z && z.f == &x); pd(x.b == &z && z.b == &y && y.b == &x);
    remque(&y); pd(x.f == &z && z.f == &x && x.b == &z && z.b == &x); pd(y.f == &z && y.b == &x); nl();
    return 0;
}
