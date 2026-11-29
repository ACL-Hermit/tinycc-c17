#include <stdio.h>
enum a { A1 = 0x7fffffff };
enum b { B1 = 0x80000000u };
enum c { C1 = -1, C2 = 0x80000000u };
enum d { D1 = -0x80000000LL, D2 = 0x7fffffffLL };
enum f { F1 = 0, F2 = 0xffffffffffffffffULL };
int main(void){
  printf("%d %d %d %d %d %d\n", (int)sizeof(enum a), (int)sizeof(enum b), (int)sizeof(enum c), (int)sizeof(enum d), (int)sizeof(enum f), (int)sizeof(long long));
  printf("%d %d %d %d\n", A1, B1, C1, D1);
  printf("%llu\n", (unsigned long long)F2);
  return 0;
}
