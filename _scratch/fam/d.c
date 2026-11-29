#include <stdio.h>
#include <stddef.h>
struct S1 { int n; int fam[]; };
struct S2 { int n; int fam[]; int z; };
union U { int x; int y[]; };
struct S1 arr[2];
struct T { struct S1 s; int z; };
int main(void){
  struct S1 loc; int i;
  struct S1 x = { 1, { 2, 3 } };
  printf("%zu %zu\n", sizeof(struct S1), offsetof(struct S1, fam));
  return 0;
}
