#include <stdio.h>
struct P { int x, y; };
static int *gp(void) { static struct P *p = &(struct P){1,2}; return &p->x; }
int main(void){
  int i;
  /* block-scope static pointer init with compound literal */
  printf("static: %d\n", *gp());
  /* compound literal in for-init */
  for (struct P *q = &(struct P){3,4}; q->x < 5; q->x++)
    printf("fi: %d %d\n", q->x, q->y);
  /* nested compound literals */
  struct P *arr = (struct P []){ {1,2}, (struct P){3,4} };
  printf("nested: %d %d\n", arr[1].x, arr[1].y);
  /* compound literal inside sizeof of another */
  printf("sz: %d\n", (int)sizeof (struct P []){ {1,2}, {3,4} });
  /* array of struct with designators in loop */
  for (i = 0; i < 2; i++) {
    struct P *a = (struct P []){ [1] = { .y = i }, [0].x = i*10 };
    printf("da %d: %d %d %d %d\n", i, a[0].x, a[0].y, a[1].x, a[1].y);
  }
  return 0;
}
