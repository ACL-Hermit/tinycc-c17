#include <stdio.h>
#include <string.h>
struct S { int x, y; };
struct Box { struct S *p; int n; int a[4]; };
static int pr(const char *t, struct S *a, struct S *b){ printf("%s %d %d %d %d\n", t, a->x,a->y,b->x,b->y); return 0; }
int main(void){
  /* two literals in one full expression, both alive afterwards */
  struct S *a = &(struct S){1,2}, *b = &(struct S){3,4};
  pr("two", a, b);
  /* nested designated init overriding an array element set from a literal */
  struct Box bx = { .p = &(struct S){ .y = 8 }, .a = { 1,2,3,4 }, .a[1] = ((struct S){7,9}).x };
  printf("box: %d %d %d %d %d %d\n", bx.p->x, bx.p->y, bx.a[0], bx.a[1], bx.a[2], bx.n);
  /* incomplete array literal nested in struct initializer of a local */
  struct { int n; int *q; } w = { sizeof((int[]){ [3] = 1, [0] = 2 }) / sizeof(int), (int[]){ [3] = 1, [0] = 2 } };
  printf("w: %d %d %d\n", w.n, w.q[0], w.q[3]);
  /* literal whose designator overrides a member written by a literal */
  struct Box b2 = { .p = &(struct S){1,2}, .p = &(struct S){5,6} };
  printf("rep: %d %d\n", b2.p->x, b2.p->y);
  /* for-header literal survives instructions in body that allocate literals */
  int it;
  for (int *p = (int[]){10,0}; p[1] < 3; p[1]++) {
      int *t = (int[]){7,7,7};
      p[0] += t[0]*0 + 1;
      printf("hdr %d %d ", p[0], p[1]);
  }
  printf("\n");
  /* nested block: inner literal goes out of scope, outer persists */
  struct S *o = &(struct S){4,5};
  { struct S *in = &(struct S){6,7}; printf("in %d %d ", in->x, in->y); }
  { struct S *in2 = &(struct S){8,9}; printf("in2 %d %d ", in2->x, in2->y); }
  printf("out %d %d\n", o->x, o->y);
  return 0;
}
