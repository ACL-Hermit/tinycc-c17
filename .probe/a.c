#include <stddef.h>
#include <stdio.h>
struct S { int a; struct { char c; int arr[4]; } sub; };
_Static_assert(_Alignof(max_align_t) >= _Alignof(long double), "ld");
_Static_assert(_Generic(offsetof(struct S, sub.arr[2]), size_t: 1, default: 0), "ofs type");
static _Alignas(max_align_t) int g;
int main(void){
  _Alignas(max_align_t) char loc;
  printf("%zu %zu %zu %d %d\n", _Alignof(max_align_t), sizeof(max_align_t),
     (size_t)offsetof(struct S, sub.arr[2]), (int)((size_t)&loc % _Alignof(max_align_t)), (int)((size_t)&g % _Alignof(max_align_t)));
  return 0;
}
