#include <stdio.h>
#include <stddef.h>

/* 3+ levels: struct > union > struct > anonymous union */
struct Deep {
    int lead;
    union {
        struct {
            int x;
            union {
                int u1;
                struct { short s1, s2; };
            };
            int y;
        };
        long long big;
    };
    int tail;
};

struct Deep g1 = { .lead = 1, .x = 2, .u1 = 0x12345678, .y = 3, .tail = 4 };
struct Deep g2 = { .lead = 1, .x = 2, .u1 = 0x12345678, .s1 = 0, .tail = 4 };
struct Deep g3 = { 1, 2, 3, 4 };

int main(void)
{
    struct Deep a = { .lead = 1, .x = 2, .u1 = 0x12345678, .y = 3, .tail = 4 };
    struct Deep b = { .lead = 1, .x = 2, .u1 = 0x12345678, .s1 = 0, .tail = 4 };
    struct Deep c = { 1, 2, 3, 4 };
    struct Deep d = { 1, { 2 }, 3, 4 };
    printf("g1 %d %d %x %d %d\n", g1.lead, g1.x, g1.u1, g1.y, g1.tail);
    printf("g2 %d %d %x %d %d\n", g2.lead, g2.x, g2.u1, g2.y, g2.tail);
    printf("g3 %d %d %x %d %d\n", g3.lead, g3.x, g3.u1, g3.y, g3.tail);
    printf("a  %d %d %x %d %d\n", a.lead, a.x, a.u1, a.y, a.tail);
    printf("b  %d %d %x %d %d\n", b.lead, b.x, b.u1, b.y, b.tail);
    printf("c  %d %d %x %d %d\n", c.lead, c.x, c.u1, c.y, c.tail);
    printf("d  %d %d %x %d %d\n", d.lead, d.x, d.u1, d.y, d.tail);
    printf("ofs %d %d %d %d %d %d\n",
        (int)offsetof(struct Deep, lead), (int)offsetof(struct Deep, x),
        (int)offsetof(struct Deep, u1), (int)offsetof(struct Deep, s2),
        (int)offsetof(struct Deep, y), (int)offsetof(struct Deep, tail));
    printf("ofs2 %d %d\n", (int)offsetof(struct Deep, big), (int)sizeof(struct Deep));
    printf("sizeof u1 %d %d %d\n", (int)sizeof(a.u1), (int)_Alignof(struct Deep), (int)_Alignof(a.big));
    return 0;
}
