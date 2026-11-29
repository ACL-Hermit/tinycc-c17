#include <stdio.h>
#include <string.h>

struct S { int a, b; };
struct Leaf { int x, y; };
struct Inner { struct Leaf arr[3]; int z; };
struct Outer { struct Inner inner; int t; };
struct Node { int val; struct Node *next; };
struct Node gn = { .val = 1, .next = &(struct Node){ .val = 2, .next = &(struct Node){ .val = 3 } } };

static void dirty(void)
{
    unsigned char buf[512];
    memset(buf, 0xAA, sizeof buf);
    __asm__ volatile("" : : "r"(buf) : "memory");
}

int main(void)
{
    int i;
    /* unevaluated branch of ?: must not run initializers, and pointer must
       stay valid until end of block */
    for (i = 0; i < 3; i++) {
        struct S *p = (i & 1) ? &(struct S){ .a = 10 + i, .b = 20 + i }
                              : &(struct S){ .a = 30 + i, .b = 40 + i };
        dirty();
        printf("cond %d: %d %d\n", i, p->a, p->b);
    }
    {
        int x = 0;
        struct S *p = (x && ((x = 1), 1)) ? &(struct S){ .a = 1, .b = 2 }
                                          : &(struct S){ .a = 3, .b = 4 };
        printf("and: %d %d %d\n", p->a, p->b, x);
        /* unevaluated operand of || must not run its initializers */
        x = 0;
        struct S *q = 1 ? &(struct S){ .a = 5, .b = 6 } : &(struct S){ .a = 7, .b = 8 };
        dirty();
        printf("or: %d %d %d\n", q->a, q->b, x);
    }
    /* two identical-type literals in one expression are distinct objects */
    {
        int *p = &(int){ 1 }, *q = &(int){ 1 };
        printf("distinct: %d %d\n", p != q, *p == *q);
        *(int *)p = 9;
        printf("indep: %d %d\n", *(int *)p, *q);
        printf("inline: %d\n", &(int){ 1 } != &(int){ 1 });
    }
    /* array of pointer to compound literals in one expression */
    {
        struct S *a = &(struct S){ 1, 2 }, *b = &(struct S){ 1, 2 };
        a->a = 99;
        printf("indep2: %d %d %d\n", a->a, a->b, b->a);
    }
    /* nested designator chains, zero-init and override */
    {
        struct Outer o = (struct Outer){
            .inner.arr[2].x = 42,
            .inner.arr[0] = (struct Leaf){ .x = 7, .y = 8 },
            .t = 5
        };
        printf("chain: %d %d %d %d %d %d %d %d\n",
               o.inner.arr[0].x, o.inner.arr[0].y,
               o.inner.arr[1].x, o.inner.arr[1].y,
               o.inner.arr[2].x, o.inner.arr[2].y,
               o.inner.z, o.t);
    }
    {
        /* later designator for a member must not clobber sibling members */
        struct Outer o = (struct Outer){ .inner.arr[1] = { 5, 6 }, .inner.arr[1].y = 9 };
        printf("ovr: %d %d %d %d\n", o.inner.arr[1].x, o.inner.arr[1].y,
               o.inner.arr[0].x, o.inner.z);
    }
    /* incomplete array bounds from designators */
    {
        int *a = (int []){ [5] = 10, [2] = 3 };
        printf("bound: %d %d\n",
               sizeof((int []){ [5] = 10, [2] = 3 }) == 6 * sizeof(int),
               (int)(sizeof a / sizeof a[0]));
        printf("bvals: %d %d %d %d\n", a[2], a[5], a[0], a[3]);
    }
    /* file-scope nested pointers */
    printf("gn: %d %d %d\n", gn.val, gn.next->val, gn.next->next->val);
    printf("gnnull: %d\n", gn.next->next->next == 0);
    return 0;
}
