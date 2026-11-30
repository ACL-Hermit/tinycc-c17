#include <stdio.h>
#include <string.h>
struct P { int x, y; };
struct Q { struct P p[2]; int t; };
union U { int i; struct P p; };
struct A { int a[3]; };
static struct Q gq = { .p[1].y = 3, .p[0].x = 1, .t = 7 };
int main(void) {
    /* nested designator chain inside a compound literal */
    struct Q q = (struct Q){ .p[1].y = 3, .p[0].x = 1, .t = 7 };
    printf("q: %d %d %d %d %d\n", q.p[0].x, q.p[0].y, q.p[1].x, q.p[1].y, q.t);
    printf("gq: %d %d %d %d %d\n", gq.p[0].x, gq.p[0].y, gq.p[1].x, gq.p[1].y, gq.t);
    /* compound literal brace-elided nested aggregate */
    struct Q q2 = (struct Q){ 1, 2, 3, 4, 5 };
    printf("q2: %d %d %d %d %d\n", q2.p[0].x, q2.p[0].y, q2.p[1].x, q2.p[1].y, q2.t);
    /* union compound literal with designator */
    union U u = (union U){ .p = { .y = 4 } };
    printf("u: %d %d\n", u.p.x, u.p.y);
    /* string compound literal */
    char *s = (char []){ "hello" };
    printf("s: %s %d\n", s, (int)sizeof((char []){ "hello" }));
    /* sizeof of nested compound literal with designators */
    printf("sz: %d\n", (int)sizeof((struct Q){ .p[1].y = 1 }));
    /* compound literal in a conditional yielding struct */
    struct P p = 1 ? (struct P){ 1, 2 } : (struct P){ 3, 4 };
    printf("p: %d %d\n", p.x, p.y);
    /* assignment between compound literals */
    struct A a = (struct A){ .a[1] = 5 };
    struct A b = (struct A){ 9 };
    a = b;
    printf("a: %d %d %d\n", a.a[0], a.a[1], a.a[2]);
    /* nested compound literal inside an initializer list */
    struct Q q3 = (struct Q){ .p[0] = (struct P){ 8, 9 }, .t = 1 };
    printf("q3: %d %d %d %d %d\n", q3.p[0].x, q3.p[0].y, q3.p[1].x, q3.p[1].y, q3.t);
    /* designator into array of arrays */
    int (*m)[2] = (int [][2]){ [1] = { 5, 6 }, [0] = { 3, 4 } };
    printf("m: %d %d %d %d\n", m[0][0], m[0][1], m[1][0], m[1][1]);
    return 0;
}
