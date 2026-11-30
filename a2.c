#include <stdio.h>
#include <stdalign.h>
struct S { _Alignas(1) int x; };
int main(){ printf("%d %d\n", (int)alignof(struct S), (int)sizeof(struct S)); return 0; }
