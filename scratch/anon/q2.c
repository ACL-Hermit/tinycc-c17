#include <stdio.h>
struct S { int a; struct { int b; struct { int c; union { int d; struct { int e; int f; }; }; }; }; int g; };
int main(void){
  struct S s = { 1, { 2, { 3, { 4, { 5, 6 } } } }, 7 };
  printf("%d %d %d %d %d %d %d\n", s.a, s.b, s.c, s.d, s.e, s.f, s.g);
  struct S t = { .g = 7, .f = 6, .e = 5, .d = 4, .c = 3, .b = 2, .a = 1 };
  printf("%d %d %d %d %d %d %d\n", t.a, t.b, t.c, t.d, t.e, t.f, t.g);
  return 0;
}
