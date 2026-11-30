#include <stdatomic.h>
#include <stdio.h>
int main(void){
  /* pointer atomics */
  int x=1,y=2; _Atomic(int*) p;
  atomic_init(&p,&x); printf("%d\n", atomic_load(&p)==&x);
  int *old = atomic_exchange(&p,&y); printf("%d\n", old==&x);
  atomic_store(&p,&x); printf("%d\n", *atomic_load(&p));
  /* const-qualified atomic */
  const _Atomic(int) ca = 5;
  printf("%d\n", atomic_load(&ca));
  /* volatile atomic */
  volatile _Atomic(int) va;
  atomic_init(&va, 3); printf("%d\n", atomic_load(&va));
  /* arrays of atomic */
  _Atomic(int) arr[3];
  atomic_init(&arr[0],1); atomic_store(&arr[1],2);
  printf("%d %d\n", atomic_load(&arr[0]), atomic_load(&arr[1]));
  /* _Atomic in a cast / sizeof */
  printf("%d %d\n", (int)sizeof(_Atomic(long long)), (int)_Alignof(_Atomic(char)));
  return 0;
}
