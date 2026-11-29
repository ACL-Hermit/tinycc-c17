#include <stdio.h>
#include <stddef.h>

/* 3 levels nesting */
struct Outer {
    int tag;
    struct {
        int a;
        union {
            int u;
            struct { short lo, hi; };
        };
        struct { int deep; };
    };
    union {
        int x;
        struct { char c0, c1, c2, c3; };
    } named_but_anon_members;
    int tail;
};

struct Outer g1 = { .tag = 1, .a = 2, .u = 3, .deep = 4, .x = 5, .tail = 6 };
struct Outer g2 = { 1, 2, { 3 }, { 4 }, { 5 }, 6 };
struct Outer g3 = { .tag = 1, .a = 2, .c1 = 9, .deep = 4, .tail = 6 };

int main(void)
{
    struct Outer s = { 0 };
    struct Outer l1 = { .tag = 1, .a = 2, .hi = 7, .deep = 4, .tail = 6 };
    const struct Outer cs = { 1, 2, { 3 }, { 4 }, { 5 }, 6 };
    printf("%d %d %d %d %d %d %d\n", g2.tag, g2.a, g2.u, g2.deep, g2.x, g2.tail);
    printf("%d %d %d %d %d %d\n", g1.tag, g1.a, g1.u, g1.deep, g1.x, g1.tail);
    printf("%d %d %d %d\n", g3.tag, g3.a, g3.c1, g3.deep);
    printf("%d %d %d %d %d\n", l1.tag, l1.a, l1.hi, l1.deep, l1.tail);
    s.u = 42; s.deep = 43; s.tail = 44;
    printf("%d %d %d\n", s.u, s.deep, s.tail);
    printf("%d\n", (int)offsetof(struct Outer, deep));
    printf("%d\n", (int)offsetof(struct Outer, c2));
    _Generic(cs.deep, const int: 1, default: 0);
    printf("ok\n");
    return 0;
}
