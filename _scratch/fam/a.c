#include <stdio.h>
#include <stddef.h>
struct S1 { char c; int f[]; };
struct S2 { char c; double f[]; };
struct S3 { int n; _Alignas(16) char pad; int f[]; };
struct S4 { struct { int a, b; }; int f[]; };
int main(void){
  printf("S1 %d %d\n", (int)sizeof(struct S1), (int)offsetof(struct S1,f));
  printf("S2 %d %d al %d\n", (int)sizeof(struct S2), (int)offsetof(struct S2,f), (int)_Alignof(struct S2));
  printf("S3 %d %d al %d\n", (int)sizeof(struct S3), (int)offsetof(struct S3,f), (int)_Alignof(struct S3));
  printf("S4 %d %d\n", (int)sizeof(struct S4), (int)offsetof(struct S4,f));
  return 0;
}
