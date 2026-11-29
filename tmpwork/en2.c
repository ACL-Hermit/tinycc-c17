#include <stdio.h>
enum U { U0 = 0, U1 = 1 };
enum S { S0 = -1, S1 = 1 };
enum A { A0 };
enum B { B0 };
enum L { L0 = 0x80000000u };
#define T(e) _Generic((e), int: "int", unsigned: "uint", long: "long", \
    unsigned long: "ulong", long long: "llong", unsigned long long: "ullong", \
    default: "other")
int main(void){
  printf("sizeof U=%d S=%d L=%d align U=%d\n", (int)sizeof(enum U), (int)sizeof(enum S), (int)sizeof(enum L), (int)_Alignof(enum U));
  printf("U0 const:%s (enum U)0:%s (enum S)0:%s\n", T(U0), T((enum U)0), T((enum S)0));
  printf("sizeof(U0)=%d sizeof(U1-1)=%d\n", (int)sizeof(U0), (int)sizeof(U1-1));
  printf("(enum U)0 < -1: %d  (enum S)0 < -1: %d\n", (enum U)0 < -1, (enum S)0 < -1);
  printf("gen U vs S: %s ; A vs B: %s ; L const: %s\n",
     _Generic((enum U)0, enum S: "S", default: "none"),
     _Generic((enum A)0, enum B: "B", enum A: "A", default: "none"), T(L0));
  { enum U e = U0; (void)e; }
  return 0;
}
