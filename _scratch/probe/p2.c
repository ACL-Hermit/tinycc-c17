#include <stdio.h>
#include <stddef.h>
struct A { unsigned int a : 3; int : 0; unsigned int b : 5; };
struct B { unsigned char a; int : 0; unsigned char b; };
struct C { _Bool p : 1; _Bool : 0; _Bool q : 1; };
struct D { unsigned : 0; unsigned int x : 1; };
int main(void){
  printf("A: size=%zu off b=%zu\n", sizeof(struct A), offsetof(struct A,b));
  printf("B: size=%zu off b=%zu\n", sizeof(struct B), offsetof(struct B,b));
  printf("C: size=%zu off q=%zu\n", sizeof(struct C), offsetof(struct C,q));
  printf("D: size=%zu off x=%zu\n", sizeof(struct D), offsetof(struct D,x));
  printf("_Bool gen: %d\n", _Generic((_Bool)0, _Bool:1, default:0));
  { struct C c={1,1}; printf("c.p=%d c.q=%d\n", c.p, c.q); }
  return 0;
}
