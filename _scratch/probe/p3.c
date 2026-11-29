#include <stdio.h>
#include <stddef.h>
struct A { unsigned int a : 3; int : 0; unsigned int b : 5; };
struct B { unsigned char a; int : 0; unsigned char b; };
struct C { _Bool p : 1; _Bool : 0; _Bool q : 1; };
struct D { unsigned : 0; unsigned int x : 1; };
struct E { char c; _Bool b : 1; };
int main(void){
  printf("A: size=%zu\n", sizeof(struct A));
  printf("B: size=%zu\n", sizeof(struct B));
  printf("C: size=%zu\n", sizeof(struct C));
  printf("D: size=%zu\n", sizeof(struct D));
  printf("E: size=%zu off b=%zu\n", sizeof(struct E), offsetof(struct E,b));
  printf("gen u4: %d\n", _Generic(((struct A*)0)->b, int:1, unsigned int:2, default:0));
  printf("gen bf_bool: %d\n", _Generic(((struct C*)0)->p, int:1, _Bool:3, default:0));
  printf("gen bf_int4: %d\n", _Generic(((struct A*)0)->a, int:1, unsigned int:2, default:0));
  printf("gen bool: %d\n", _Generic((_Bool)0, _Bool:5, default:0));
  return 0;
}
