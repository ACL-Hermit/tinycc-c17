#include <stdio.h>

#define GEN(x) _Generic((x), int: 1, unsigned int: 2, unsigned long long: 3, \
        long long: 4, _Bool: 5, unsigned char: 6, int: 7, default: 0)

int main(void)
{
    struct { unsigned int u : 3; } u3 = { 1 };
    struct { unsigned int u : 31; } u31 = { 1 };
    struct { unsigned int u : 32; } u32 = { 1 };
    struct { signed int s : 1; } s1 = { 1 };
    struct { signed int s : 5; } s5 = { 1 };
    struct { int p : 5; } p5 = { 1 };
    struct { unsigned char c : 3; } c3 = { 1 };
    struct { unsigned short h : 9; } h9 = { 1 };
    struct { _Bool b : 1; } b1 = { 1 };
    struct { unsigned long long q : 40; } q40 = { 1 };
    struct { unsigned long long q : 32; } q32 = { 1 };

    printf("u3  gen=%d sz=%d neg=%d arith=%d\n", GEN(+u3.u), (int)sizeof(+u3.u),
           (int)-u3.u, (u3.u - 2) < 0);
    printf("u31 gen=%d sz=%d\n", GEN(+u31.u), (int)sizeof(+u31.u));
    printf("u32 gen=%d sz=%d cmp=%d\n", GEN(+u32.u), (int)sizeof(+u32.u),
           (u32.u - 2) < 0);
    printf("s1  gen=%d val=%d neg=%d\n", GEN(+s1.s), (int)s1.s, (int)-s1.s);
    printf("s5  gen=%d val=%d\n", GEN(+s5.s), (int)s5.s);
    printf("p5  gen=%d val=%d\n", GEN(+p5.p), (int)p5.p);
    printf("c3  gen=%d sz=%d cmp=%d\n", GEN(+c3.c), (int)sizeof(+c3.c), (c3.c - 2) < 0);
    printf("h9  gen=%d sz=%d\n", GEN(+h9.h), (int)sizeof(+h9.h));
    printf("b1  gen=%d val=%d neg=%d\n", GEN(+b1.b), (int)b1.b, (int)-b1.b);
    printf("q40 gen=%d sz=%d\n", GEN(+q40.q), (int)sizeof(+q40.q));
    printf("q32 gen=%d sz=%d\n", GEN(+q32.q), (int)sizeof(+q32.q));
    printf("~c3=%d ~u3=%d ~b1=%d\n", (int)~c3.c, (int)~u3.u, (int)~b1.b);
    printf("shift c3=%d u3=%d\n", (int)(c3.c >> 1), (int)(u3.u >> 1));
    return 0;
}
