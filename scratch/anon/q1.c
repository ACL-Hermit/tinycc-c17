#include <stdio.h>
#include <stddef.h>
struct Inner { int a; int b; };
struct Outer { int tag; union { struct Inner in; struct { int x; int y; }; }; };
int main(void){
  struct Outer o = { .tag = 1, .x = 2, .y = 3 };
  printf("%d %d %d\n", o.tag, o.x, o.y);
  printf("%d %d %d\n", o.in.a, o.in.b, (int)sizeof(struct Outer));
  printf("%d %d\n", (int)offsetof(struct Outer, x), (int)offsetof(struct Outer, in.b));
  o.in.a = 9; printf("%d\n", o.x);
  struct Outer o2 = o;
  printf("%d %d %d\n", o2.tag, o2.x, o2.y);
  return 0;
}
