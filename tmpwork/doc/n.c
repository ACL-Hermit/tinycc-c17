#include <stdio.h>
#include <stdnoreturn.h>
#include <stdatomic.h>
#include <stddef.h>
static _Thread_local int tl = 5;
struct S { int a; union { int b; float c; }; struct { int d; }; };
noreturn static void die(void){ for(;;){} }
int main(void){
  atomic_int ai = ATOMIC_VAR_INIT(7);
  atomic_store(&ai, 9);
  int v = atomic_load(&ai);
  atomic_fetch_add(&ai, 2);
  printf("atomic=%d %d lockfree=%d\n", v, (int)ai, ATOMIC_INT_LOCK_FREE);
  printf("tl=%d\n", tl);
  struct S s = { .a=1, .b=2, .d=3 };
  printf("anon=%d %d %d\n", s.a, s.b, s.d);
  printf("sizeof S=%zu\n", sizeof s);
  if (0) die();
  return 0;
}
