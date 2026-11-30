#include <stdio.h>

/* nested anonymous aggregates: member lookup */
struct N {
    struct {
        int a;
        union {
            int b;
            struct { int c; int d; };
        };
    };
    int e;
};

/* anonymous union designated init override */
struct O {
    int pad;
    union {
        struct { int a, b; };
        long long c;
    };
    int tail;
};

int main(void)
{
    struct N n;
    struct O o1 = { .pad = 1, .a = 10, .b = 20, .c = 0, .tail = 2 };
    struct O o2 = { .c = -1LL, .a = 5 };
    struct O o3 = { .a = 1, .b = 2, .tail = 7 };

    n.a = 1; n.b = 2; n.c = 3; n.d = 4; n.e = 5;
    printf("N %d %d %d %d %d\n", n.a, n.b, n.c, n.d, n.e);

    printf("o1 %d %lld %d\n", o1.pad, o1.c, o1.tail);
    printf("o2 %d %d %d %lld %d\n", o2.pad, o2.a, o2.b, o2.c, o2.tail);
    printf("o3 %d %d %d %lld %d\n", o3.pad, o3.a, o3.b, o3.c, o3.tail);
    printf("sizeof O %d N %d\n", (int)sizeof(struct O), (int)sizeof(struct N));
    return 0;
}
