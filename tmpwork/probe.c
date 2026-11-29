#include <stdio.h>
#include <string.h>

struct P { int x, y; };
struct N { struct P p; int z[3]; };
struct O { struct P s; int t; };

static void clobber(void)
{
    unsigned char buf[512];
    memset(buf, 0xAA, sizeof buf);
    asm volatile("" : : "r"(buf) : "memory");
}

int main(void)
{
    int i;

    /* 1. subobject override: .s={6,7} then .s.x=5, .s.y must stay 7 */
    {
        struct O o = (struct O){ .s = { 6, 7 }, .s.x = 5 };
        printf("sub1: %d %d %d\n", o.s.x, o.s.y, o.t);
    }
    {
        struct O o = (struct O){ .s = { .y = 7 }, .s.x = 5 };
        printf("sub2: %d %d %d\n", o.s.x, o.s.y, o.t);
    }

    /* 2. dirty stack partial nested designators in a loop */
    {
        clobber();
        struct N n = (struct N){ .p.y = 5, .z[2] = 9 };
        printf("dirty: %d %d %d %d %d\n", n.p.x, n.p.y, n.z[0], n.z[1], n.z[2]);
    }
    for (i = 0; i < 3; i++) {
        clobber();
        struct N n = (struct N){ .p.y = i, .z[2] = i + 1 };
        printf("dloop %d: %d %d %d %d %d\n", i, n.p.x, n.p.y, n.z[0], n.z[1], n.z[2]);
    }

    /* 3. array size deduction with designators */
    {
        int *a = (int []){ [2] = 10, 20, [0] = 1 };
        printf("dsize: %d\n", (int)(sizeof (int []){ [2] = 10, 20, [0] = 1 }));
        printf("darr: %d %d %d %d\n", a[0], a[1], a[2], a[3]);
        printf("dsizeof: %d\n", (int)sizeof (int []){ [2] = 10, 20, [0] = 1 });
        a[1] = 42;
        printf("dmutable: %d\n", a[1]);
    }

    /* 4. lvalue semantics */
    printf("lv1: %d\n", ((struct P){ 1, 2 }).x += 10);
    printf("lv2: %d\n", ++(int){ 4 });
    {
        int *py = &((struct P){ .x = 3, .y = 8 }).y;
        printf("lvy: %d\n", *py);
    }

    /* 5. conditional/short-circuit branches */
    {
        struct P *p = 0 ? &(struct P){ 1, 2 } : &(struct P){ 3, 4 };
        printf("sc1: %d %d\n", p->x, p->y);
    }
    {
        int x = 0;
        struct P *p = (x && (x = 1)) ? &(struct P){ 5, 6 } : &(struct P){ 7, 8 };
        printf("sc2: %d %d %d\n", p->x, p->y, x);
    }
    return 0;
}
