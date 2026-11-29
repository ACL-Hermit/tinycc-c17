#include <stdio.h>
#include <stddef.h>
#include <stdalign.h>
struct S { char c; _Alignas(16) int x; };
struct T { _Alignas(64) char c; };
_Alignas(32) int g1;
int main(void) {
  _Alignas(64) char loc;
  alignas(16) int l2 = 3;
  printf("sizeof_alignof=%d size_t=%d\n", (int)sizeof(_Alignof(int)), (int)sizeof(size_t));
  printf("g1 %% 32 = %d\n", (int)((size_t)&g1 % 32));
  printf("loc %% 64 = %d\n", (int)((size_t)&loc % 64));
  printf("l2 %% 16 = %d val=%d\n", (int)((size_t)&l2 % 16), l2);
  printf("S: off=%d align=%d size=%d\n", (int)offsetof(struct S,x), (int)alignof(struct S), (int)sizeof(struct S));
  printf("T: align=%d size=%d\n", (int)alignof(struct T), (int)sizeof(struct T));
  printf("defs %d %d\n", __alignas_is_defined, __alignof_is_defined);
  return 0;
}
