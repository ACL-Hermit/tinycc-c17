#include <stdio.h>
#include <stddef.h>
struct P { double d; char c; char fam[]; };
struct H { char c; double fam[]; };
struct A { int n; struct B { double d; } b; double fam[]; };
struct Anon { char c; struct { int x; }; long fam[]; };
struct U { int n; union { int a; double b; } u; char fam[]; };
int main(void){
  printf("P: size=%zu off=%zu\n", sizeof(struct P), offsetof(struct P, fam));
  printf("H: size=%zu off=%zu\n", sizeof(struct H), offsetof(struct H, fam));
  printf("A: size=%zu off=%zu\n", sizeof(struct A), offsetof(struct A, fam));
  printf("Anon: size=%zu off=%zu\n", sizeof(struct Anon), offsetof(struct Anon, fam));
  printf("U: size=%zu off=%zu\n", sizeof(struct U), offsetof(struct U, fam));
  return 0;
}
