#include <stdio.h>
enum E { A = 1<<4, B = A*2, C = sizeof(int), D = -1, E_MAX = B - A };
int a[1+2*3];
int b[(A+B)/2];
int c[sizeof(long) == 8 ? 2 : 3];
int d[E_MAX];
char e[(int)3.9 + 1];
int main(void){
  printf("%zu %zu %zu %zu %zu\n", sizeof a/sizeof a[0], sizeof b/sizeof b[0],
         sizeof c/sizeof c[0], sizeof d/sizeof d[0], sizeof e/sizeof e[0]);
  return 0;
}
