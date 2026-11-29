#include <stdio.h>
#include <stddef.h>
struct S { char tag; double data[]; };
struct S2 { double x; char tag; char data[]; };
struct S3 { int n; char fam[]; };
int main(void){
  printf("sizeof S=%d off=%d align=%d\n", (int)sizeof(struct S), (int)offsetof(struct S,data), (int)_Alignof(struct S));
  printf("sizeof S2=%d off=%d align=%d\n", (int)sizeof(struct S2), (int)offsetof(struct S2,data), (int)_Alignof(struct S2));
  printf("sizeof S3=%d off=%d\n", (int)sizeof(struct S3), (int)offsetof(struct S3,fam));
  return 0;
}
