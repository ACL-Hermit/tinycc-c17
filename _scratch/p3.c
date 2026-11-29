#include <stdio.h>
#include <stddef.h>

struct S {
    int a;
    union {
        int u;
        struct { short lo, hi; };
    };
    struct {
        char c;
        struct { int deep; };
    };
    int z;
};

union U {
    struct { int x, y; };
    struct { long long ll; };
};

static struct S g1 = { .lo = 1, .hi = 2, .deep = 3, .z = 4, .a = 5 };
static struct S g2 = { 1, { .u = 7 }, { 'q', { 9 } }, 11 };
static union U gu = { .y = 8 };

int main(void)
{
    struct S s = { 0 };
    struct S *p = &s;
    union U u = { .ll = 0x1122334455667788LL };

    s.a = 1; s.u = 2; s.deep = 3; s.z = 4; s.c = 'x';
    printf("A %d %d %d %d %c\n", s.a, s.u, s.deep, s.z, s.c);
    printf("B %d %d %d %d %d %d\n", g1.a, g1.lo, g1.hi, g1.deep, g1.z, g1.u);
    printf("C %d %d %c %d %d %d\n", g2.a, g2.u, g2.c, g2.deep, g2.z, g2.lo);
    printf("D %d %d %d\n", gu.x, gu.y, gu.ll);
    printf("E %d %d %d\n", u.x, u.y, u.lo);
    printf("F %d %d\n", p->deep, p->hi);
    printf("G off %zu %zu %zu %zu %zu\n", offsetof(struct S, a), offsetof(struct S, u),
           offsetof(struct S, deep), offsetof(struct S, z), offsetof(struct S, c));
    printf("H sz %zu %zu\n", sizeof(struct S), sizeof(union U));
    {
        struct S t = { .u = 5, .lo = 6 };
        struct S t2 = { .a = 1, .u = 5 };
        struct S t3 = { .lo = 2 };
        printf("I %d %d %d | %d %d | %d %d\n", t.u, t.lo, t.hi, t2.a, t2.u, t3.lo, t3.hi);
    }
    {
        /* address of anonymous member and pointer to it */
        short *q = &s.lo;
        printf("J %d\n", *q);
        printf("K %d\n", (int)((char*)&s.deep - (char*)&s));
    }
    return 0;
}
