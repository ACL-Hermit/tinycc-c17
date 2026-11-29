#include <stdio.h>

enum A { A0, A1, A2, };            /* trailing comma */
enum B { B0 = -1, B1 = 0 };        /* negative -> signed */
enum C { C0 = 0x80000000u };       /* large unsigned */

typedef enum { T0, T1, } TE;

int main(void)
{
    printf("sizeof enum A=%d sizeof A0=%d\n", (int)sizeof(enum A), (int)sizeof(A0));
    printf("A1 is int: %d\n", _Generic(A1, int: 1, unsigned: 2, default: 0));
    printf("sizeof enum B=%d\n", (int)sizeof(enum B));
    printf("B1 is int: %d\n", _Generic(B1, int: 1, unsigned: 2, default: 0));
    printf("sizeof enum C=%d\n", (int)sizeof(enum C));
    printf("C0 is unsigned: %d\n", _Generic(C0, int: 1, unsigned: 2, unsigned long: 3, long: 4, default: 0));
    printf("(enum C)-1 < 0: %d\n", (enum C)-1 < 0);
    printf("B neg: %d\n", B0 < 0);
    {
        enum A a = A2;
        int i = a;
        printf("conv %d\n", i);
    }
    return 0;
}
