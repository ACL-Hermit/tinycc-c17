#include <stdio.h>
struct S { int a[]; };
struct T { int n; char c[]; };
struct U { int n; int :0; char c[]; };
int main(void){
  printf("%d %d %d\n", (int)sizeof(struct S), (int)sizeof(struct T), (int)sizeof(struct U));
  printf("U c off=%d\n", (int)__builtin_offsetof(struct U,c));
  return 0;
}
