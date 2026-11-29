#include <stdio.h>
typedef union { struct { unsigned char lo, hi; }; unsigned short w; } W;
struct S { int k; struct { int m; } named; union { int n; float f; }; };
static struct S gs = { .k = 1, .named.m = 2, .n = 3 };
int main(void){
  W w; w.w = 0x1234;
  printf("%02x %02x %d %d %d\n", w.lo, w.hi, gs.k, gs.named.m, gs.n);
  struct S s2 = gs;
  printf("%d %d\n", s2.named.m, s2.n);
  return 0;
}
