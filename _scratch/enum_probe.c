#include <stdio.h>
enum A { A0, A1, };
enum { B0 = 0, B1 = 1, };
typedef enum { C0, } C;
struct S { enum { D0, } d; int x; };
enum E1 { E1a };
enum E2 { E2a };
int main(void) {
    enum A a = A1;
    printf("%d %d %d\n", a, B1, C0);
    /* enum constants are int in _Generic */
    printf("const int sel: %d\n", _Generic(A0, int: 1, default: 0));
    printf("sizeof(int)==sizeof(enum A): %d\n", (int)(sizeof(int)==sizeof(enum A)));
    /* incompatibility tests */
    printf("e1 vs e2 generic: %d\n", _Generic((enum E1)0, enum E1: 1, enum E2: 2, default: 3));
    printf("enum vs int generic: %d\n", _Generic((enum E1)0, enum E1: 1, int: 2, default: 3));
    {
        enum E1 *p = (enum E2 *)0;
        (void)p;
    }
    return 0;
}
