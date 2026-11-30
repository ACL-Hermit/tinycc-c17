#include <stdio.h>
#include <stddef.h>
struct A { char c; double d[]; };
struct B { double d; char c; char fam[]; };
struct C { long long ll; char c; char fam[]; };
struct D { struct { int x; } anon; char fam[]; };
int main(void){
  printf("A off=%d size=%d\n", (int)offsetof(struct A,d), (int)sizeof(struct A));
  printf("B off=%d size=%d\n", (int)offsetof(struct B,fam), (int)sizeof(struct B));
  printf("C off=%d size=%d\n", (int)offsetof(struct C,fam), (int)sizeof(struct C));
  printf("D off=%d size=%d\n", (int)offsetof(struct D,fam), (int)sizeof(struct D));
  return 0;
}
