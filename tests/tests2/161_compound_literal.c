/* Compound literals: lifetime, freshness and nested designated initializers */
#include <stdio.h>
#include <string.h>

struct P { int x, y; };
struct N { struct P p; int z[3]; };
struct S2 { struct { int a[2]; } s[2]; };
struct O { struct P s; int t; };
typedef struct { int a[256]; } BIG;

static int sum(const int *a, int n)
{
    int s = 0, i;
    for (i = 0; i < n; i++)
        s += a[i];
    return s;
}

/* scribble over the stack below this frame so that a later compound
   literal cannot inherit stale (non-zero) bytes */
static void clobber_stack(void)
{
    unsigned char buf[512];
    memset(buf, 0xAA, sizeof buf);
    asm volatile("" : : "r"(buf) : "memory");
}

/* returning a compound literal by value must copy it out before the
   function's frame (which holds the literal) is destroyed */
static struct P make(int a)
{
    return (struct P){ a, a + 1 };
}

/* a literal lives until the end of its enclosing block, which includes
   calls made from that block, and each call gets a fresh object */
static void fresh(int base)
{
    int *v = (int []){ base, base + 1, base + 2 };
    clobber_stack();
    sum(v, 3);
    printf("ret: %d %d %d\n", v[0], v[1], v[2]);
}

/* file-scope compound literals have static storage duration (C17 6.5.2.5p5) */
static struct P *gp = &(struct P){ .x = 1, .y = 2 };
static int *garr = (int []){ 7, 8, 9 };
static struct P *gpi = &(struct P){ .y = 5, .x = 4 };

int main(void)
{
    int i, last = 0;

    /* a compound literal in a loop is a fresh object each iteration */
    for (i = 0; i < 3; i++) {
        int *p = (int []){ i, i + 1, i + 2 };
        printf("loop %d: %d %d %d\n", i, p[0], p[1], p[2]);
    }

    /* the loop body's storage is reclaimed on each iteration */
    for (i = 0; i < 100000; i++) {
        BIG v = (BIG){ .a[0] = i, .a[255] = i + 1 };
        last = v.a[0] + v.a[255];
    }
    printf("loopbig: %d\n", last);

    /* distinct literals in one block do not alias */
    {
        int *a = (int []){ 1, 2 }, *b = (int []){ 3, 4 };
        int *c = (int []){ 5, 6 }, *d = (int []){ 7, 8 };
        printf("alias: %d %d %d %d\n", a[0], a[1], b[0], b[1]);
        printf("many: %d %d %d %d\n", c[0], c[1], d[0], d[1]);
        printf("cmp: %d %d\n", &(int){ 1 } == &(int){ 2 }, &(int){ 1 } != &(int){ 1 });
    }

    /* nested blocks: an outer literal survives an inner block's literal */
    {
        int *outer = (int []){ 1, 2 };
        {
            int *inner = (int []){ 3, 4 };
            printf("nest: %d %d %d %d\n", outer[0], outer[1], inner[0], inner[1]);
        }
        printf("after: %d %d\n", outer[0], outer[1]);
    }

    /* nested designated initializers inside a compound literal */
    {
        struct N n = (struct N){ .p = { .y = 2, .x = 1 },
                                 .z = { [2] = 9, [0] = 7 } };
        printf("desig: %d %d %d %d %d\n",
               n.p.x, n.p.y, n.z[0], n.z[1], n.z[2]);
    }

    /* chained designators on nested aggregates */
    {
        struct S2 v = (struct S2){ .s[0].a = { 1, 2 },
                                   .s[1].a[1] = 5 };
        printf("deep: %d %d %d %d\n",
               v.s[0].a[0], v.s[0].a[1], v.s[1].a[0], v.s[1].a[1]);
    }

    /* designators naming distinct subobjects merge (C17 6.7.9p19), and a
       later initializer for a whole subobject overrides an earlier one for
       one of its members */
    {
        struct O o = (struct O){ .s.x = 1, .s.y = 2, .t = 4 };
        struct O o2 = (struct O){ .s.x = 5, .s = (struct P){ 6, 7 } };
        struct O o3 = (struct O){ .t = 4, .s = (struct P){ .y = 9 } };
        printf("over: %d %d %d\n", o.s.x, o.s.y, o.t);
        printf("over2: %d %d %d\n", o2.s.x, o2.s.y, o2.t);
        printf("over3: %d %d %d\n", o3.s.x, o3.s.y, o3.t);
    }

    /* a later designator for a member of an already initialized subobject
       changes only that member: the rest of the subobject keeps its value
       (the initializer must not re-zero .s) */
    {
        struct O o = (struct O){ .s = { 6, 7 }, .s.x = 5 };
        struct O o2 = (struct O){ .s = { .y = 7 }, .s.x = 5 };
        printf("sub: %d %d %d\n", o.s.x, o.s.y, o.t);
        printf("sub2: %d %d %d\n", o2.s.x, o2.s.y, o2.t);
    }

    /* partially initialized aggregates zero-fill the remaining members,
       even when stack memory holds non-zero garbage (in a loop, after a
       helper has scribbled over the stack) */
    {
        struct N n;
        clobber_stack();
        n = (struct N){ .p.y = 5, .z[2] = 9 };
        printf("dirty: %d %d %d %d %d\n",
               n.p.x, n.p.y, n.z[0], n.z[1], n.z[2]);
    }
    for (i = 0; i < 3; i++) {
        struct N n = (struct N){ .p.y = i, .z[2] = i + 1 };
        clobber_stack();
        printf("dloop %d: %d %d %d %d %d\n", i,
               n.p.x, n.p.y, n.z[0], n.z[1], n.z[2]);
    }

    /* an array compound literal without a size deduces it from the largest
       designator; the skipped elements are zeroed and the object is a
       modifiable lvalue */
    {
        int *a = (int []){ [2] = 10, 20, [0] = 1 };
        printf("dsize: %d\n",
               sizeof (int []){ [2] = 10, 20, [0] = 1 } == 4 * sizeof (int));
        printf("darr: %d %d %d %d\n", a[0], a[1], a[2], a[3]);
        a[1] = 42;
        printf("dmut: %d\n", a[1]);
    }

    /* a compound literal is a modifiable lvalue (C17 6.5.2.5p4) */
    printf("lmemb: %d\n", ((struct P){ 1, 2 }).x += 10);
    printf("lincr: %d\n", ++(int){ 4 });
    {
        int *py = &((struct P){ .x = 3, .y = 8 }).y;
        printf("laddr: %d\n", *py);
    }

    fresh(10);
    fresh(20);

    /* return a compound literal by value */
    {
        struct P p = make(10);
        printf("retval: %d %d\n", p.x, p.y);
    }

    /* post-increment of a member of a compound literal lvalue */
    {
        int v = ((struct P){ .x = 4, .y = 9 }).x++;
        printf("postincr: %d\n", v);
    }

    /* a compound literal in the controlling expression of a for loop is
       re-evaluated (fresh object) on every iteration */
    {
        int k, s = 0;
        for (k = 0; k < 3 && (int []){ k }[0] < 10; k++)
            s += (int []){ k, k * 2 }[1];
        printf("forctl: %d\n", s);
    }

    /* compound literal passed by address */
    printf("arg: %d\n", sum((const int []){ 4, 5, 6 }, 3));

    /* conditional operator between two literals */
    {
        struct P *p = 1 ? &(struct P){ 10, 20 } : &(struct P){ 0, 0 };
        printf("cond: %d %d\n", p->x, p->y);
    }
    {
        int x = 0;
        struct P *p = (x && (x = 1)) ? &(struct P){ 5, 6 }
                                     : &(struct P){ 7, 8 };
        printf("shortcircuit: %d %d %d\n", p->x, p->y, x);
        /* the unevaluated operand of || must not run its initializers */
        x = 5;
        int y = (x == 5) || ((x = 99), 0);
        printf("or: %d %d\n", x, y);
    }

    /* element of an array-of-struct literal */
    printf("aos: %d\n", ((struct P []){ { 1, 2 }, { .x = 3, .y = 4 } })[1].y);

    /* file-scope literals are stable and still live here */
    printf("global: %d %d %d %d %d\n",
           gp->x, gp->y, garr[0], garr[1], garr[2]);
    printf("globalinit: %d %d\n", gpi->x, gpi->y);

    /* sizeof/_Alignof must not emit the literal nor its side effects */
    {
        int calls = 0;
        printf("sizeof: %d\n",
               sizeof (int []){ calls++, calls++ } == 2 * sizeof (int));
        printf("alignof: %d\n",
               _Alignof(struct P)
               == _Alignof ((struct P){ calls++, calls++ }));
        printf("calls: %d\n", calls);
    }

    /* address of a literal member compares as expected within one object */
    {
        struct P *q = &(struct P){ 7, 8 };
        printf("addr: %d\n", &q->x == (int *)q);
    }

    return 0;
}
