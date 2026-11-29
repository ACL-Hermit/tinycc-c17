#include <stdio.h>
#include <stddef.h>
struct S1 { int a; union { int b; struct { int c; int d; }; }; int e; };
struct S1 g1 = { 1, { .b = 2 }, 5 };
struct S1 g2 = { .a = 1, .c = 3, .d = 4, .e = 5 };
int main(void){
  struct S1 s = { .a=1, .c=30, .d=40, .e=5 };
  printf("%d %d %d %d %d\n", s.a, s.c, s.d, s.e, (int)sizeof s);
  printf("%d %d %d %d %d\n", g1.a, g1.c, g1.d, g1.e, (int)offsetof(struct S1, d));
  printf("%d %d %d %d\n", g2.a, g2.c, g2.d, g2.e);
  s.b = 7; printf("%d %d\n", s.c, s.b);
  return 0;
}
