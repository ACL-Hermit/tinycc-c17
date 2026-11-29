#include <stdio.h>
#include <string.h>
struct S { int a, b; };
struct Q { struct { int v[3]; } in; int t; };
struct ND { int val; struct ND *next; };
static struct Q *gq = &(struct Q){ .in.v[1] = 4, .t = 6 };
static struct ND *chain = &(struct ND){ 1, &(struct ND){ 2, &(struct ND){ 3, 0 } } };
static int *ga = (int []){ [4] = 1, [1] = 2 };

static void dirty(void)
{
    unsigned char b[256];
    memset(b, 0x5A, sizeof b);
    __asm__ volatile("" : : "r"(b) : "memory");
}
static int side(int *p) { dirty(); return *p; }

int main(void)
{
    int i;
    /* literal as argument, evaluated before a clobbering call in the same
       full expression */
    printf("arg1: %d\n", side(&(int){ 7 }));

    /* literal in loop condition and in body, survives inner blocks */
    for (i = 0; i < 2; i++) {
        struct S *p = &(struct S){ i, i + 1 };
        int j;
        for (j = 0; j < 2; j++) {
            int *q = (int []){ j * 10 };
            printf("nest %d %d: %d %d %d\n", i, j, p->a, p->b, *q);
        }
        dirty();
        printf("keep %d: %d %d\n", i, p->a, p->b);
    }

    /* ?: with array compound literals, sizes differ, pointer survives */
    {
        int *p = 1 ? (int []){ 1, 2, 3 } : (int []){ 0 };
        dirty();
        printf("arrcond: %d %d %d\n", p[0], p[1], p[2]);
    }

    /* nested ?: with literals, unevaluated branches */
    {
        int t = 0;
        struct S *p = (t ? &(struct S){ 1, 2 } : (t ? &(struct S){ 3, 4 }
                                                      : &(struct S){ 5, 6 }));
        printf("ncond: %d %d\n", p->a, p->b);
        t = 1;
        p = (t ? &(struct S){ 1, 2 } : &(struct S){ 3, 4 });
        printf("ncond2: %d %d\n", p->a, p->b);
    }

    /* || / && unevaluated literals must not clobber evaluated ones */
    {
        int z = 0;
        struct S *p = &(struct S){ 8, 9 };
        int r = (z != 0) || (p->a == 8 && 1);
        struct S *q = (z != 0) ? &(struct S){ 100, 100 } : p;
        printf("sc: %d %d %d %d\n", r, q->a, q->b, p->a);
    }

    /* comma operator literal address outlives sequence point */
    {
        struct S *p = (0, &(struct S){ 11, 12 });
        dirty();
        printf("comma: %d %d\n", p->a, p->b);
    }

    /* nested designators with array-of-struct and override */
    {
        struct Q q = (struct Q){ .in.v[2] = 9, .in = { .v = { 1, 2, 3 } }, .in.v[1] = 8 };
        printf("q: %d %d %d %d\n", q.in.v[0], q.in.v[1], q.in.v[2], q.t);
    }
    {
        struct Q q = (struct Q){ .in.v[0] = 1, .in.v[2] = 3, .in.v[1] = 2 };
        printf("q2: %d %d %d %d\n", q.in.v[0], q.in.v[1], q.in.v[2], q.t);
    }
    /* designator on a literal inside a literal */
    {
        struct Q q = (struct Q){ .in = (struct { int v[3]; }){ .v[2] = 5 }, .t = 4 };
        printf("q3: %d %d %d %d\n", q.in.v[0], q.in.v[1], q.in.v[2], q.t);
    }
    printf("gq: %d %d %d %d\n", gq->in.v[0], gq->in.v[1], gq->in.v[2], gq->t);
    printf("ga: %d %d %d\n", ga[1], ga[4], (int)(sizeof ga / sizeof ga[0]));
    printf("chain: %d %d %d\n", chain->val, chain->next->val, chain->next->next->val);

    /* sizeof of compound literal with designators, no side effects */
    {
        int c = 0;
        size_t n = sizeof((int []){ [c++] = 1, [7] = 2 });
        printf("szd: %d %d\n", (int)n, c);
    }
    /* assignment from literal: whole aggregate copy */
    {
        struct S s, t;
        s = (struct S){ 1, 2 };
        t = (struct S){ .b = 7 };
        printf("asg: %d %d %d %d\n", s.a, s.b, t.a, t.b);
        s = t;
        printf("asg2: %d %d\n", s.a, s.b);
    }
    return 0;
}
