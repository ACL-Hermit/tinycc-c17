#include <stdio.h>
#include <limits.h>
enum trail { A, B, C, };           /* trailing comma */
enum trail2 { D = 5, };            /* single, trailing comma */
enum t3 { };                        /* empty - should error? probe */
enum big { POS = 0x80000000u };
enum neg { NEG = -1 };
enum mixed { MIX = -1, MIX2 = 0xffffffffu };
int main(void){
  printf("%d %d %d\n", A, B, C);
  printf("%d\n", D);
  printf("pos=%d size=%d sign-ok=%d\n", POS, (int)sizeof(enum big), POS > 0);
  printf("sizeof enum trail=%d neg=%d\n", (int)sizeof(enum trail), (int)NEG);
  printf("mixed=%lld %lld\n", (long long)MIX2, (long long)MIX);
  return 0;
}
