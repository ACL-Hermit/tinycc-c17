#include <stdio.h>
struct Inner { int arr[5]; };
struct Outer { struct Inner *p; struct Inner in; int k; };
struct Pair { int x, y; };
struct S { int x, y; };
struct Q { struct S s; int z; };

struct Outer go = { .p = &(struct Inner){ .arr = { [2] = 7, [0] = 3 } },
                    .in = (struct Inner){ .arr = { [1] = 5 } } };
static int gsz = sizeof((int[]){ [4] = 1, [1] = 2 });

int main(void){
  struct Outer o = { .p = &(struct Inner){ .arr = { [2] = 7, [0] = 3 } },
                     .in = (struct Inner){ .arr = { [1] = 5 } } };
  printf("loc: %d %d %d %d %d %d\n", o.p->arr[0],o.p->arr[2],o.in.arr[0],o.in.arr[1],o.k,o.p->arr[4]);
  printf("glb: %d %d %d %d\n", go.p->arr[0],go.p->arr[2],go.in.arr[1],go.k);
  printf("gsz: %d\n", gsz);
  struct Q q = { .s = { .x = 1 } };
  (void)q;
  struct Q q2 = { .s = { 1, 2 }, .s.y = ((struct Pair){ 10, 20 }).y };
  printf("ov: %d %d %d\n", q2.s.x, q2.s.y, q2.z);
  struct S arr[2] = { [0] = (struct S){1,2}, [0].x = 99 };
  printf("ov2: %d %d %d %d\n", arr[0].x, arr[0].y, arr[1].x, arr[1].y);
  printf("sz: %d\n", sizeof((int[]){ [4] = 1, [1] = 2 }) == 5*sizeof(int));
  return 0;
}
