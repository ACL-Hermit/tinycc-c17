#include <stdio.h>
#include <stdalign.h>
#include <stddef.h>
struct S { char c; _Alignas(16) int x; };
struct T { _Alignas(32) char c; };
_Alignas(32) _Alignas(8) int g1;
_Alignas(8) _Alignas(32) int g2;
int main(void){
  printf("S: off=%d size=%d align=%d\n", (int)offsetof(struct S,x), (int)sizeof(struct S), (int)_Alignof(struct S));
  printf("T: size=%d align=%d\n", (int)sizeof(struct T), (int)_Alignof(struct T));
  printf("addr g1%%32=%d g2%%32=%d\n", (int)((unsigned long)&g1 % 32), (int)((unsigned long)&g2 % 32));
  return 0;
}
