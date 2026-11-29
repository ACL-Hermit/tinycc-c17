#include <stdio.h>
#include <stddef.h>
#include <string.h>

struct A {
    int tag;
    struct {
        int a;
        struct {
            int m;
            union { int u1; struct { short s1, s2; }; };
            int n;
        };
    };
    int tail;
};

struct BF {
    union {
        int raw;
        struct { unsigned lo:4, hi:4; };
    };
    int z;
};

struct Out { int p; struct { const int cx; int cy; }; };

static struct A gs = { .tag = 1, .a = 2, .m = 3, .u1 = 0x11223344, .tail = 9 };
static struct A gs2 = { 1, 2, 3, { .s1 = 5, .s2 = 6 }, 7, 9 };

int main(void)
{
    struct A l = { .tag = 1, .a = 2, .m = 3, .u1 = 4, .n = 5, .tail = 6 };
    struct A l2 = { 1, 2, 3, { .s1 = 5, .s2 = 6 }, 7, 9 };
    struct A *p = &l;
    printf("%d %d %d %d %d %d\n", l.tag, l.a, l.m, l.u1, l.n, l.tail);
    printf("%d %d %d %d %d %d\n", l2.tag, l2.a, l2.m, l2.s1, l2.s2, l2.n);
    printf("%d %d %d %x %d %d\n", gs.tag, gs.a, gs.m, gs.u1, gs.u1, gs.tail);
    printf("%d %d %d %d %d %d\n", gs2.tag, gs2.a, gs2.m, gs2.s1, gs2.s2, gs2.n);
    printf("pf=%d,%d,%d\n", p->tag, p->s1, p->tail);
    printf("off: %zu %zu %zu %zu %zu\n", offsetof(struct A, a), offsetof(struct A, m),
           offsetof(struct A, u1), offsetof(struct A, s2), offsetof(struct A, n));
    printf("sz=%zu align=%zu\n", sizeof(struct A), _Alignof(struct A));
    printf("anon addr ok=%d\n", (char*)&l.a - (char*)&l == offsetof(struct A, a));
    {
        struct BF bf; memset(&bf, 0, sizeof bf);
        bf.lo = 3; bf.hi = 5;
        printf("bf lo=%u hi=%u raw=%x z=%d\n", bf.lo, bf.hi, bf.raw, bf.z);
        printf("off rawoff=%zu looff=%zu\n", offsetof(struct BF, raw), offsetof(struct BF, lo));
    }
    {
        /* union override: later designator replaces whole union state */
        struct A u = { .tag = 1, .a = 2, .m = 3, .u1 = 7, .tail = 3 };
        struct A u2 = { .tag = 1, .a = 2, .m = 3, .s1 = 7, .tail = 3 };
        printf("u=%d u2.s1=%d u2.tag=%d u2.tail=%d\n", u.u1, u2.s1, u2.tag, u2.tail);
    }
    return 0;
}
