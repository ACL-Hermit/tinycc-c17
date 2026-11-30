#include <stdio.h>
#include <stdalign.h>
_Alignas(32) _Alignas(8) int a;
_Alignas(8) _Alignas(32) int b;
_Alignas(0) int c;
int main(){ printf("%d %d %d\n", (int)alignof(a), (int)alignof(b), (int)alignof(c)); return 0; }
