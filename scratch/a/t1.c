#include <stdio.h>
#include <stdalign.h>
_Alignas(32) _Alignas(8) int g1;
int g2;
_Alignas(1) int g3;
_Alignas(char) int g4;
struct S { char c; _Alignas(16) int x; char d; };
struct T { _Alignas(1) long long x; };
_Alignas(0) int g5;
int main(void){
  printf("g1 %d g2 %d g3 %d g4 %d g5 %d\n",
    (int)_Alignof(g1), (int)_Alignof(g2), (int)_Alignof(g3), (int)_Alignof(g4), (int)_Alignof(g5));
  printf("(uintptr)g1%%64=%d\n", (int)((unsigned long)&g1 % 64));
  printf("S sizeof=%d xoff=%d align=%d\n", (int)sizeof(struct S), (int)__builtin_offsetof(struct S,x), (int)_Alignof(struct S));
  printf("T sizeof=%d align=%d\n", (int)sizeof(struct T), (int)_Alignof(struct T));
  _Alignas(32) char buf[3];
  printf("buf mod 32 = %d\n", (int)((unsigned long)buf % 32));
  printf("size_t? %d\n", _Generic(_Alignof(int), size_t: 1, default: 0));
  printf("is_defined %d %d\n", __alignas_is_defined, __alignof_is_defined);
  return 0;
}
