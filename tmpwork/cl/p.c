#include <stdio.h>
#include <string.h>
struct P { int x, y; };
struct W { int a[4]; };
struct U { union { int i; char c[4]; } u; int t; };
struct A { struct P p[2]; int n; };
static int sum(const int *a, int n){int s=0,i;for(i=0;i<n;i++)s+=a[i];return s;}
static void dirty(void){ volatile unsigned char b[256]; memset((void*)b,0x5A,sizeof b); }

int main(void){
  int i;
  /* 1. designator override sequence: later whole-subobject overrides, then member */
  { struct A a = (struct A){ .p[0].x=1, .p[1]={2,3}, .p[0].y=9, .n=7 };
    printf("1: %d %d %d %d %d\n", a.p[0].x,a.p[0].y,a.p[1].x,a.p[1].y,a.n); }
  /* 2. array designator then positional continues from last index */
  { int *a = (int[]){ [2]=5, 6, 7, [1]=1, 2 };
    printf("2: %d %d %d %d %d %d\n", a[0],a[1],a[2],a[3],a[4],a[5]); }
  /* 3. nested designator into union, then other union member */
  { struct U u = (struct U){ .u.c[0]=1, .t=5 };
    printf("3: %d %d %d\n", u.u.c[0], u.u.i, u.t); }
  /* 4. compound literal inside another literal's initializer */
  { struct A a = (struct A){ .p = { (struct P){4,5}, (struct P){.y=8} }, .n=3 };
    printf("4: %d %d %d %d %d\n", a.p[0].x,a.p[0].y,a.p[1].x,a.p[1].y,a.n); }
  /* 5. block-scope static pointer to compound literal: static storage duration */
  { int *sp = (int[]){11,12,13}; printf("5: %d %d %d\n", sp[0],sp[1],sp[2]); }
  /* 6. literal in loop body must be re-initialized, not accumulate */
  { long s=0; for(i=0;i<3;i++){ struct W w = (struct W){ .a[1]=i };
      s += w.a[0]+w.a[1]+w.a[2]+w.a[3]; } printf("6: %ld\n", s); }
  /* 7. literal after dirty stack, positional partial init zero-fills */
  { dirty(); struct W w = (struct W){ 1 }; 
    printf("7: %d %d %d %d\n", w.a[0],w.a[1],w.a[2],w.a[3]); }
  /* 8. array of literals via pointer arithmetic */
  { struct P *p = (struct P[]){ {1,2},{3,4},{5,6} }; printf("8: %d %d %d\n", p[0].x,p[1].y,p[2].x); }
  /* 9. sizeof does not evaluate nested literal initializers */
  { int n=0; size_t z = sizeof (struct A){ .p[0].x = n++, .n = n++ };
    printf("9: %d %d\n", (int)z, n); }
  /* 10. return literal from loop and use */
  { int s=0; for(i=0;i<3;i++){ int *p=(int[]){i,i*2}; s+=p[0]+p[1]; } printf("10: %d\n", s); }
  /* 11. conditional: only taken branch's literal initialized */
  { int n=0; struct P *p = (0 ? &(struct P){ .x=n++ } : &(struct P){ .y=4 });
    printf("11: %d %d %d\n", p->x,p->y,n); }
  /* 12. nested brace elision in designated literal */
  { struct A a = (struct A){ .p = { 1,2,3,4 }, .n = 1 };
    printf("12: %d %d %d %d %d\n", a.p[0].x,a.p[0].y,a.p[1].x,a.p[1].y,a.n); }
  /* 13. compound literal assigned to struct, then modified */
  { struct P p; p = (struct P){ .x=1,.y=2 }; p.x=3; printf("13: %d %d\n",p.x,p.y); }
  /* 14. literal in switch controlling expr / case body */
  { int r=0; switch(((struct P){.x=2}).x){ case 2: r = ((struct P){.y=7}).y; break; default: r=-1; }
    printf("14: %d\n", r); }
  /* 15. nested designated init of struct with array of struct inside */
  { struct A a = (struct A){ .p[1].x = 3, .p[0] = { .y = 6 }, .n = 2 };
    printf("15: %d %d %d %d %d\n", a.p[0].x,a.p[0].y,a.p[1].x,a.p[1].y,a.n); }
  /* 16. address-of literal at block scope comparing stability */
  { int *a = (int[]){1,2}; int *b = &(int){5}; printf("16: %d %d %d\n", a[0],a[1],*b); }
  /* 17. function arg literal, nested call order */
  { printf("17: %d\n", sum((int[]){1,2,3},3) + sum((int[]){4,5},2)); }
  /* 18. designated member then positional continues in nested array */
  { int *a = (int[]){ .0 }; (void)a; }
  return 0;
}
