#include <stdio.h>

enum A { A0, A1, A2, };
enum B { B0 = -1, B1 = 0 };
enum C { C0 = 0x80000000u };
enum D { D0 = -1, D1 = 0x80000000u };
enum E1 { E1a = 1 };
enum E2 { E2a = 1 };
enum Fwd;

typedef enum { T0, T1, } TE;

#define P(x) printf(#x " = %d\n", (int)(x))

int main(void)
{
    P(sizeof(enum A)); P(sizeof(A0));
    P(_Generic(A1, int: 1, unsigned int: 2, default: 0));
    P(sizeof(enum B)); P(_Generic(B1, int: 1, unsigned: 2, default: 0));
    P(sizeof(enum C)); P(_Generic(C0, int: 1, unsigned: 2, default: 0));
    P((enum C)-1 < 0);
    P(sizeof(enum D)); P(_Generic(D0, long: 1, unsigned long: 2, default: 0));
    P(sizeof(TE)); P(sizeof(enum Fwd *));
    {
        enum A x = A2;
        enum B y = B0;
        long z = x;
        P(z); P(y < 0);
        enum E2 e2 = (enum E1)E1a;
        P(e2 == E2a);
    }
    {
        enum A { A0 = 99 };   /* shadowing */
        P(A0);
    }
    P(A0);
    printf("done\n");
    return 0;
}
