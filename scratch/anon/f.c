#include <stdio.h>
#include <stddef.h>
struct A { int p; struct { struct { int q; int r; }; union { int s; long t; }; }; int u; };
int main(void){
  printf("size=%d offs=%d,%d,%d,%d\n", (int)sizeof(struct A),
     (int)offsetof(struct A,q),(int)offsetof(struct A,r),
     (int)offsetof(struct A,s),(int)offsetof(struct A,u));
  return 0;
}
