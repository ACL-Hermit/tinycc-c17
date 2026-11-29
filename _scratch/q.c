#include <stdatomic.h>
#include <stdio.h>
const _Atomic int ci = 5;
int main(void){
  _Atomic int a = 1;
  int _Atomic b = 2;
  _Atomic(int) c = 3;
  _Atomic(_Bool) f = 0;
  atomic_init(&a, 7);
  printf("%d %d %d %d\n", atomic_load(&a), atomic_load(&b), atomic_load(&c), (int)atomic_load(&f));
  printf("const %d\n", atomic_load(&ci));
  return 0;
}
