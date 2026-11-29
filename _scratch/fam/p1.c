#include <stdio.h>
#include <stddef.h>
struct S { char a; double fam[]; };
struct A { union { int a; }; int fam[]; };
struct B { struct { int x; }; int fam[]; };
int main(void){
  printf("sizeof S=%zu off=%zu align=%zu\n", sizeof(struct S), offsetof(struct S, fam), _Alignof(struct S));
  printf("sizeof A=%zu off=%zu\n", sizeof(struct A), offsetof(struct A, fam));
  printf("sizeof B=%zu off=%zu\n", sizeof(struct B), offsetof(struct B, fam));
  return 0;
}
