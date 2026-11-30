#include <stdio.h>
enum { E1 = 1+2*3, E2 = E1 << 2, E3 = (int)sizeof(int), E4 = 'A', E5 = -1u >> 1, E6 = 1 ? 7 : 8, E7 = (3,4) };
int a1[2+3];
int a2[E2/4];
int a3[(int)sizeof a1];
static int f(void){ switch(5){
  case 1+4: return 1;
  case (2*3): return 2;
  default: return 3; } }
int main(void){
  printf("%d\n", (int)(sizeof a1/sizeof a1[0]));
  printf("%d\n", (int)(sizeof a3/sizeof a3[0]));
  printf("%d %d %d %d %d %d\n", E2, E3, E4, (int)E5, E6, E7);
  printf("%d\n", f());
  return 0;
}
