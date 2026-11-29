#include <stdio.h>
#include <stddef.h>
struct S {
    int x;
    union { int x; int y; };   /* duplicate member x: constraint violation */
};
int main(void){ struct S s; s.x=1; printf("%d\n", s.x); return 0; }
