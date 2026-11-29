#include <stdio.h>
/* integer constant expression domains */
enum { M = -7 / 2, N = -7 % 2, P = 7u / 2 * -1 };   /* unsigned wrap */
int a[(3 > 2) + (2 > 3) + !0];
int b[sizeof(int) * 2 - 4];
int c[(1, 2) == 2 ? 1 : 0];   /* comma inside parens is NOT allowed? */
int main(void){
  printf("%d %d %u\n", M, N, P);
  printf("%zu %zu %zu\n", sizeof a/sizeof a[0], sizeof b/sizeof b[0], sizeof c/sizeof c[0]);
  return 0;
}
