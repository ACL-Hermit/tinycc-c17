#include <stdalign.h>
#include <stdio.h>
#include <stdint.h>
_Alignas(32) _Alignas(8) int g1;
_Alignas(0) int g0;
_Alignas(1) int gbad;
struct S { _Alignas(1) int x; };
int main(void){ _Alignas(64) char l; printf("%d %d %d %d\n", (int)alignof(g1),(int)alignof(g0),(int)alignof(struct S),(int)((uintptr_t)&l & 63)); return 0; }
