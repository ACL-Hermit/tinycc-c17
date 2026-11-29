#include <stdio.h>
int main(void) {
  int n = 5, i, k;
  int a[n];
  int (*p)[n] = &a;
  printf("sizeof a = %d\n", (int)sizeof a);
  printf("sizeof *p = %d\n", (int)sizeof *p);
  printf("sizeof(int[n]) = %d\n", (int)sizeof(int[n]));
  printf("sizeof(int(*)[n]) = %d\n", (int)sizeof(int(*)[n]));
  printf("_Alignof(int[n]) = %d\n", (int)_Alignof(int[n]));
  printf("_Alignof(a) = %d\n", (int)_Alignof(a));
  printf("alignof *p = %d\n", (int)_Alignof(*p));
  printf("(int(*)[n])0 + 2 - p delta = %d\n", (int)((int(*)[n])0 + 2 - (int(*)[n])0));
  /* sizeof element */
  printf("sizeof a[2] = %d elem=%d\n", (int)sizeof a[2], (int)sizeof *a);
  /* side effect: bound evaluated exactly once for sizeof(int[m++]) */
  k = 3;
  printf("sizeof(int[k++]) = %d, k=%d\n", (int)sizeof(int[k++]), k);
  /* vla in sizeof type at runtime */
  i = 7;
  printf("sizeof(int[i][3]) = %d\n", (int)sizeof(int[i][3]));
  printf("sizeof(int[3][i]) = %d\n", (int)sizeof(int[3][i]));
  printf("sizeof (int(*)[i]) = %d\n", (int)sizeof(int(*)[i]));
  /* not evaluated when operand is a pointer expression */
  i = 4;
  printf("sizeof &a = %d\n", (int)sizeof(&a));
  /* sizeof on VLA bound with side effect in type of pointer deref */
  printf("sizeof(*p) again = %d\n", (int)sizeof(*p));
  return 0;
}
