#include <stdio.h>
#include <string.h>

struct P { int x, y; };
struct Q { struct P p; char s[8]; };
union U { int i; struct P p; };
struct Anon { struct { int a, b; }; int c; };

static struct P garr[] = { (struct P){1,2}, (struct P){.y = 4, .x = 3} };
static struct Q gq = { .p = (struct P){ .y = 6, .x = 5 }, .s = "hi" };
static int *gip = (int[]){ [2] = 7, 8 };
static struct Q *gqp = &(struct Q){ .p = { .x = 1 }, .s = "yo" };

int main(void)
{
    struct P arr[] = { (struct P){1,2}, (struct P){.y = 4, .x = 3} };
    struct Q q = { .p = (struct P){ .y = 6, .x = 5 }, .s = "hi" };
    int *ip = (int[]){ [2] = 7, 8 };
    union U u = (union U){ .p = { 9, 10 } };
    struct Anon an = (struct Anon){ .a = 1, .b = 2, .c = 3 };
    int i;

    printf("%d %d %d %d\n", arr[0].x, arr[0].y, arr[1].x, arr[1].y);
    printf("%d %d %s\n", q.p.x, q.p.y, q.s);
    printf("%d %d %d\n", ip[0], ip[2], ip[3]);
    printf("%d %d\n", u.p.x, u.p.y);
    printf("%d %d %d\n", an.a, an.b, an.c);
    printf("%d %d %d %d\n", garr[0].x, garr[0].y, garr[1].x, garr[1].y);
    printf("%d %d %s\n", gq.p.x, gq.p.y, gq.s);
    printf("%d %d %d\n", gip[0], gip[2], gip[3]);
    printf("%d %d %s\n", gqp->p.x, gqp->p.y, gqp->s);

    /* compound literal used as a whole initializer of a nested aggregate */
    {
        struct Q q2;
        q2 = (struct Q){ .p = { .y = 2 }, .s = "ab" };
        printf("%d %d %s\n", q2.p.x, q2.p.y, q2.s);
    }

    /* deeply nested designators without inner braces */
    {
        struct Q q3 = (struct Q){ .p.y = 11, .s[1] = 'Z' };
        printf("%d %d %d %d %s\n", q3.p.x, q3.p.y, q3.s[0], q3.s[1], q3.s);
    }

    /* string in a compound literal */
    {
        struct Q *pq = &(struct Q){ .p = { 1, 2 }, .s = "str" };
        printf("%s %d\n", pq->s, pq->p.y);
    }

    /* array of literals indexed immediately */
    printf("%d\n", ((struct P[]){ {1,2}, {3,4} })[1].x);

    /* nested compound literal inside compound literal */
    {
        struct Q *pq = &(struct Q){ .p = *(struct P[]){ {1,2}, {3,4} },
                                    .s = "n" };
        printf("%d %d\n", pq->p.x, pq->p.y);
    }

    /* designator re-initializing nested subobject then member */
    {
        struct Q q4 = (struct Q){ .p = { 1, 2 }, .p.y = 20, .s = "q" };
        printf("%d %d %s\n", q4.p.x, q4.p.y, q4.s);
    }

    (void)i;
    return 0;
}
