#include <stdio.h>
enum E { A, B };
enum N { X = -1, Y };
enum Big { BIG = 0x80000000U };
enum Huge { H = 1LL << 40 };
typedef enum { T1, T2, } TE;   /* trailing comma + typedef */
enum Single { S1, };
struct S { enum E e; };

#define TY(x) _Generic((x), int: "int", unsigned: "unsigned", long: "long", unsigned long:"unsigned long", long long:"llong", unsigned long long:"ullong", default:"other")
int main(void) {
    printf("sizeof enum E=%d N=%d Big=%d Huge=%d TE=%d Single=%d\n",
        (int)sizeof(enum E), (int)sizeof(enum N), (int)sizeof(enum Big),
        (int)sizeof(enum Huge), (int)sizeof(TE), (int)sizeof(enum Single));
    printf("A type: %s\n", TY(A));
    printf("BIG type: %s\n", TY(BIG));
    printf("H type: %s\n", TY(H));
    printf("(enum E)0 type: %s\n", TY((enum E)0));
    printf("(enum N)0 type: %s\n", TY((enum N)0));
    printf("(enum Big)0 type: %s\n", TY((enum Big)0));
    printf("(enum Huge)0 type: %s\n", TY((enum Huge)0));
    printf("(enum E)-1 > 0: %d\n", (enum E)-1 > 0);
    printf("(enum N)-1 > 0: %d\n", (enum N)-1 > 0);
    printf("A=%d B=%d X=%d Y=%d BIG=%lld H=%lld\n", A,B,X,Y,(long long)BIG,(long long)H);
    return 0;
}
