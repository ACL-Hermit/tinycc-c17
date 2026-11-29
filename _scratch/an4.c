#include <stdio.h>
struct F { int n; struct { int a[3]; }; union { struct { short s; }; int i; }; };
int main(void){
  struct F f = { .n=1, .a={1,2,3}, .s=7 };
  printf("%d %d %d %d %d\n", f.n, f.a[0], f.a[2], f.s, (int)sizeof f);
  struct F *p=&f; p->a[1]=5; p->i=9; printf("%d %d\n", f.a[1], p->s);
  return 0;
}
