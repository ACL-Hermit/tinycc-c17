#include <stdio.h>
/* enum constant types */
enum Small { S0 = 0x7fffffff };            /* int */
enum Un { U0 = 0x80000000 };               /* unsigned int */
enum Big { B0 = 0xffffffffffffffffULL };   /* unsigned long long */
enum Neg { N0 = -1, N1 = 0x80000000 };     /* long long */
#define T(e) _Generic((e), int: "int", unsigned: "uint", long: "long", \
        unsigned long: "ulong", long long: "llong", unsigned long long: "ullong", \
        default: "other")
int main(void) {
    printf("S0 %s\n", T(S0));
    printf("U0 %s\n", T(U0));
    printf("B0 %s\n", T(B0));
    printf("N0 %s N1 %s\n", T(N0), T(N1));
    printf("sizeof S0=%d U0=%d B0=%d N1=%d\n", (int)sizeof(S0), (int)sizeof(U0),
           (int)sizeof(B0), (int)sizeof(N1));
    /* integer promotion / usual arithmetic conversions */
    printf("U0+0 %s\n", T(U0 + 0));
    printf("N0+0 %s\n", T(N0 + 0));
    printf("cmp %d %d\n", -1 < U0, (long long)N0 < (long long)U0);
    /* enum variable conversions */
    { enum Un u = U0; printf("u=%u\n", u); printf("u/2=%u\n", u/2); }
    { enum Neg n = N0; printf("n=%lld\n", (long long)n); }
    /* out-of-range assignment is allowed in C (implementation-defined conv) */
    { enum Small s = 300; printf("s=%d\n", s); }
    return 0;
}
