#include <stdio.h>
#include <string.h>
struct N { int a[4]; struct { int x, y; } p; };
static void dirty(void){ volatile unsigned char b[4096]; memset((void*)b, 0x55, sizeof b); }

int main(void)
{
    int i;
    /* omitted designators must be re-zeroed each iteration even with dirty stack */
    for (i = 0; i < 3; i++) {
        struct N *n = &(struct N){ .a[1] = i + 1, .p.y = i };
        printf("r%d: %d %d %d %d %d %d %d %d\n", i, n->a[0],n->a[1],n->a[2],n->a[3],n->p.x,n->p.y, 0, 0);
        dirty();
        /* second literal in same iteration after dirtying stack */
        {
            struct N *m = &(struct N){ .a[2] = i + 9 };
            printf("s%d: %d %d %d %d %d %d\n", i, m->a[0],m->a[1],m->a[2],m->a[3],m->p.x,m->p.y);
        }
    }
    /* assignment to a dirty object via compound literal */
    for (i = 0; i < 3; i++) {
        struct N n;
        memset(&n, 0x55, sizeof n);
        n = (struct N){ .a[3] = i, .p.x = i * 2 };
        printf("a%d: %d %d %d %d %d %d\n", i, n.a[0],n.a[1],n.a[2],n.a[3],n.p.x,n.p.y);
    }
    /* sizeof/_Generic/alignof do not evaluate */
    {
        int c = 0;
        printf("sz %d\n", (int)sizeof((int[]){ c++, c++ }) == 2*(int)sizeof(int));
        printf("al %d\n", (int)_Alignof((struct N){ c++, c++ }));
        printf("gen %d\n", _Generic((struct N){ c++, c++ }, struct N: 1, default: 0));
        printf("calls %d\n", c);
    }
    /* nested partial override after whole-subobject init */
    {
        struct O { struct I { int a, b; } inner; int z; } o =
            (struct O){ .inner = { .a = 1, .b = 2 }, .inner.a = 3, .z = 7 };
        printf("part: %d %d %d\n", o.inner.a, o.inner.b, o.z);
        struct O o2 = (struct O){ .inner = (struct I){ .a = 3 }, .inner.b = 4, .z = 1 };
        printf("part2: %d %d %d\n", o2.inner.a, o2.inner.b, o2.z);
    }
    /* address stability within an iteration */
    {
        int *p = (int[]){ 1, 2 };
        int *q = (int[]){ 1, 2 };
        printf("distinct: %d\n", p != q);
        int *r = (int[]){ 3 };
        printf("same: %d\n", p == p);
        (void)r;
    }
    return 0;
}
