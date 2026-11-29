#include <stdio.h>
int side; int f(void){ side++; return 1; }
struct A { int n; int *p; int a[5]; };
/* file-scope: override a subobject that used a compound literal */
struct A ga = { .p = &(int){5}, .a = { 1,2,3 }, .a[0] = 42 };
struct A gb = { .n = 1, .n = 2 };
int gsz2 = sizeof((int[]){[3]=1})/sizeof(int);
int main(void){
  int x = 1;
  printf("un: %d %d %d\n", 0 ? &(int){f()} : &x, side, (int)sizeof((int[]){f(),f()}));
  printf("un2: %d %d\n", _Alignof((int[]){f()}), side);
  /* for header literal */
  int i;
  for (int *p = &(int){0}; *p < 2; (*p)++) printf("h%d ", *p);
  printf("\n");
  for (int *p = (int[]){0,0}; p[0] < 2; p[0]++) p[1] += p[0];
  printf("\n");
  /* while */
  { int *w = &(int){9}; int c = 0; while (c<2) { printf("w%d ", *w); c++; w = &(int){c}; } printf("%d\n",*w); }
  printf("ga: %d %d %d %d %d\n", ga.a[0], ga.a[1], ga.a[2], *ga.p, gb.n);
  printf("gsz2: %d\n", gsz2);
  return 0;
}
