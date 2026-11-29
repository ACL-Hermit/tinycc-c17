#include <stdio.h>
struct S { int a; union { int b; struct { int c; int d; }; }; int e; };
struct S gA = { 1, 2, 5 };
struct S gB = { .c = 3, .b = 9, .d = 4 };
struct S gC = { .e = 5, .a = 1, .d = 4, .c = 3 };
int main(void){
  struct S l = { 1, { 2 }, 5 };
  struct S *p = &l;
  int *pc = &l.c;
  printf("%d %d %d %d\n", gA.a, gA.b, gA.e, (int)sizeof gA);
  printf("%d %d %d %d\n", gB.a, gB.c, gB.d, gB.e);
  printf("%d %d %d %d\n", gC.a, gC.c, gC.d, gC.e);
  printf("%d %d %d %d %d\n", l.a, l.b, l.e, p->c, *pc);
  return 0;
}
