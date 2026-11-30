#include <stdio.h>
#include <string.h>
struct P { int x, y; };
struct U { union { int a; struct { short lo, hi; }; }; int t; };
struct A { struct P p[2]; int n; };
static struct P *gp2 = &(struct P){ .y = 3 };
static struct A ga = { .p[1] = { .y = 7 }, .n = 2 };
static int *gip = (int[]){ [1] = 4, [0] = 3 };
int main(void) {
    /* anonymous union designated init */
    struct U u = (struct U){ .hi = 1, .lo = 2, .t = 3 };
    printf("u: %x %d\n", u.a, u.t);
    /* nested compound literal as initializer of a member */
    struct A a = (struct A){ .p = { { 1, 2 }, { .x = 3 } }, .n = 9 };
    printf("a: %d %d %d %d %d\n", a.p[0].x, a.p[0].y, a.p[1].x, a.p[1].y, a.n);
    /* pointer to compound literal stored in a struct */
    struct { struct P *q; } sp = { &(struct P){ .x = 5, .y = 6 } };
    printf("sp: %d %d\n", sp.q->x, sp.q->y);
    /* literal array of structs with nested designators */
    struct P *ps = (struct P[]){ [1] = { .y = 3 }, [0] = { 1, 2 } };
    printf("ps: %d %d %d %d\n", ps[0].x, ps[0].y, ps[1].x, ps[1].y);
    /* sizeof does not evaluate designators */
    int c = 0;
    printf("sz: %d %d\n", (int)sizeof (struct P){ c++, c++ }, c);
    /* address-of member inside literal used in expression */
    int *q = &(struct P){ .x = 1, .y = 2 }.y;
    printf("q: %d\n", *q);
    /* literal in return of union type */
    printf("g: %d %d %d\n", gp2->x, gp2->y, ga.p[1].y);
    printf("gip: %d %d\n", gip[0], gip[1]);
    return 0;
}
