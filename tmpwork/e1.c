#include <stdio.h>
enum A { A0, A1, };            /* trailing comma */
enum B { B0 = 1, B1 = 2, };
enum C { Cbig = 0x80000000 };  /* needs unsigned int */
enum D { Dneg = -1, Dbig = 0x80000000 }; /* needs 8 bytes */
enum E { E_ll = 0x100000000LL };
int main(void) {
    printf("A %d %d\n", A0, A1);
    printf("B %d\n", B0 + B1);
    printf("sizes %d %d %d %d\n", (int)sizeof(enum A), (int)sizeof(enum C),
           (int)sizeof(enum D), (int)sizeof(enum E));
    printf("Cbig>0 %d\n", Cbig > 0);
    printf("D %d %d\n", Dneg < 0, Dbig > 0);
    printf("E %%llu %llu\n", (unsigned long long)E_ll);
    printf("cond %d\n", (enum B)5);
    return 0;
}
