#include <stdio.h>
#include <stdalign.h>
#include <stddef.h>

_Alignas(16) int g1;
_Alignas(double) char g2;
struct S { char c; _Alignas(16) int i; alignas(32) char d; };
struct T { char c; alignas(16) int i; };
struct U { int i; _Alignas(8) char c; };
alignas(64) static int g3;

int main(void)
{
  _Alignas(32) char loc[3];
  _Alignas(long long) char l2;
  printf("%d %d %d %d\n", (int)((size_t)&g1 % 16), (int)alignof(int), (int)alignof(struct S), (int)sizeof(struct S));
  printf("%d %d %d\n", (int)alignof(struct T), (int)alignof(struct U), (int)sizeof(struct T));
  printf("%d %d %d\n", (int)((size_t)loc % 32), (int)((size_t)&l2 % alignof(long long)), (int)((size_t)&g3 % 64));
  printf("%d %d\n", (int)offsetof(struct S, i), (int)offsetof(struct S, d));
  printf("%d %d\n", (int)offsetof(struct T, i), (int)offsetof(struct U, c));
  printf("%d\n", (int)alignof(g1));
  return 0;
}
