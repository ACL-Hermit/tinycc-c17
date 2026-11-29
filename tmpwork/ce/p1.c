#include <stdio.h>
enum E { A = 1 << 3, B = A * 2 - 1, C = (int)(3.9), D = sizeof(int)*2, E2 = 'a', F = -(-5), G = (5 > 3) ? 10 : 20, H = ~0u == 0xffffffffu };
int arr1[1 << 4];
int arr2[sizeof(long long)];
int arr3[A + B];
int arr4[(int)(2.7 * 3)];
char arr5[D];
int main(void) {
  printf("%d %d %d %d %d %d %d %d\n", A,B,C,D,E2,F,G,H);
  printf("%d %d %d %d %d %d\n", (int)sizeof(arr1),(int)sizeof(arr2),(int)sizeof(arr3),(int)sizeof(arr4),(int)sizeof(arr5),(int)sizeof(A+0));
  switch (42) {
  case A+0x22: printf("case expr ok\n"); break;
  case 100/2*1: printf("bad\n"); break;
  default: printf("default\n");
  }
  switch (7) {
  case (int)7.9: printf("float case folded\n"); break;
  default: printf("default2\n");
  }
  switch (3) { case sizeof(double)-5: printf("sizeof case\n"); break; default: printf("def3\n");}
  return 0;
}
