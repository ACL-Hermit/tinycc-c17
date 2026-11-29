#include <stdio.h>
struct A { unsigned int a : 3; int : 0; unsigned int b : 5; };
struct B { unsigned char a; int : 0; unsigned char b; };
struct C { _Bool p : 1; _Bool : 0; _Bool q : 1; };
struct D { unsigned : 0; unsigned int x : 1; };
struct E { char c; _Bool b : 1; };
struct F { unsigned short a:5; unsigned:0; unsigned short b:5; };
struct G { unsigned long long a:33; unsigned:0; unsigned long long b:3; };
int main(void){
  printf("A %zu B %zu C %zu D %zu E %zu F %zu G %zu\n",
   sizeof(struct A), sizeof(struct B), sizeof(struct C), sizeof(struct D),
   sizeof(struct E), sizeof(struct F), sizeof(struct G));
  return 0;
}
