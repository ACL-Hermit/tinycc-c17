#include <stdio.h>
int main(void){
  /* compound literal in for-init: scope = enclosing block of the for stmt */
  int i;
  for (int *p = &(int){40}; i < 3; i++) {
      printf("%d ", (*p)++);
  }
  printf("\n");
  /* loop body literal must not clobber p */
  int k;
  int *q = &(int){100};
  for (k = 0; k < 3; k++) {
      int *r = &(int){ k };
      printf("%d/%d ", *q, *r);
  }
  printf("\n");
  /* deeper: for header with declaration of array */
  for (int *a = (int[]){1,2,3}, n=0; n<1; n++) printf("%d%d%d\n",a[0],a[1],a[2]);
  return 0;
}
