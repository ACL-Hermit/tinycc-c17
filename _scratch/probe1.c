#include <stdio.h>
#include <stddef.h>

struct Outer {
    int tag;
    struct {
        int a;
        union {
            int b;
            struct { short c, d; };
        };
    };
    int tail;
};

int main(void)
{
    struct Outer o;
    o.tag = 1; o.a = 2; o.b = 3; o.tail = 4;
    printf("%d %d %d %d\n", o.tag, o.a, o.b, o.tail);
    printf("sizeof=%zu off_b=%zu off_c=%zu\n", sizeof(struct Outer),
           offsetof(struct Outer, b), offsetof(struct Outer, c));
    return 0;
}
