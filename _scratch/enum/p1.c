#include <stdio.h>
enum E { A, };
enum U { U0 = 0, U1 = 1 };
enum L { L0 = 0x100000000LL };
enum E x = 0;
int main(void){
  printf("gen %d %d %d %d\n", _Generic(A,int:1,default:0),
    _Generic(x,unsigned int:1,int:2,default:0),
    _Generic((enum U)0,unsigned int:1,int:2,default:0),
    _Generic((enum L)0,long long:1,default:0));
  printf("sz %d %d %d\n", (int)sizeof(A), (int)sizeof(enum U), (int)sizeof(enum L));
  printf("rel %d %d\n", (enum U)-1 > 0, (enum L)-1 > 0);
  return 0;
}
