#include <stdio.h>
struct A { int a; };
struct B { struct A; struct A; };  /* duplicate anonymous -> a ambiguous? */
int main(void){ struct B b; b.a = 1; printf("%d\n", b.a); return 0; }
