#include <stdio.h>
#include <stdalign.h>
_Alignas(32) int g1;
int _Alignas(64) g2;
_Alignas(double) char g3;
_Alignas(0) int g4;
struct S { char c; _Alignas(16) int x; };
struct S s1;
struct T { _Alignas(64) char c; };
_Alignas(16) static int gs;
int arr2[3] __attribute__((aligned(32)));
_Alignas(32) int arr3[3];
int main(void)
{
  _Alignas(32) int l1;
  _Alignas(64) char l2;
  _Alignas(0) int l3;
  char pad; _Alignas(16) int l4;
  printf("g1 %d g2 %d g3 %d g4 %d\n", (int)alignof(g1), (int)alignof(g2), (int)alignof(g3), (int)alignof(g4));
  printf("gs %d s.x %d S %d T %d arr2 %d arr3 %d\n",
    (int)alignof(gs), (int)alignof(s1.x), (int)alignof(struct S), (int)alignof(struct T), (int)alignof(arr2), (int)alignof(arr3));
  printf("l1 %d l2 %d l3 %d l4 %d\n", (int)alignof(l1), (int)alignof(l2), (int)alignof(l3), (int)alignof(l4));
  printf("addr %d %d %d %d %d %d\n",
     (int)((unsigned long)&g1 % 32), (int)((unsigned long)&g2 % 64),
     (int)((unsigned long)&l1 % 32), (int)((unsigned long)&l2 % 64),
     (int)((unsigned long)&l4 % 16), (int)((unsigned long)&gs % 16));
  printf("types %d %d %d\n", (int)_Alignof(char), (int)_Alignof(int), (int)_Alignof(double));
  return 0;
}
