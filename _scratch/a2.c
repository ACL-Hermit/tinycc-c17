#include <stdio.h>
struct Inner { int a; };
struct Outer { struct Inner; int b; };
struct Outer2 { struct Tagged { int a; }; int b; };
int main(void){ struct Outer o; o.a=1; o.b=2; struct Outer2 p; p.a=3; printf("%d %d %d\n", o.a, o.b, p.a); return 0; }
