#include <stdio.h>
enum U { U0 = 0, U1 = 1 };
enum S { S0 = -1, S1 = 1 };
enum A { A0 };
enum B { B0 };
enum L { L0 = 0x80000000u };
#define T(e) _Generic((e), int: "int", unsigned: "uint", long: "long", \
    unsigned long: "ulong", long long: "llong", unsigned long long: "ullong", \
    enum U: "enumU", enum S: "enumS", default: "other")
int main(void){
  printf("sizeof U=%zu S=%zu L=%zu\n", sizeof(enum U), sizeof(enum S), sizeof(enum L));
  printf("U0 const: %s\n", T(U0));
  printf("(enum U)0: %s\n", T((enum U)0));
  printf("(enum S)0: %s\n", T((enum S)0));
  printf("sizeof(U0)=%zu\n", sizeof(U0));
  printf("(enum U)0 < -1 : %d\n", (enum U)0 < -1);
  printf("(enum S)0 < -1 : %d\n", (enum S)0 < -1);
  printf("gen enumU vs enumS: %s\n", _Generic((enum U)0, enum S: "S", default: "no"));
  printf("gen enumA vs enumB: %s\n", _Generic((enum A)0, enum B: "B", enum A: "A", default: "no"));
  return 0;
}
