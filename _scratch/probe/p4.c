#include <stdio.h>
struct S { unsigned int u : 4; int i : 4; unsigned int u32 : 32; _Bool b : 1;
           unsigned char c : 7; unsigned short sh : 15; unsigned long long q : 40;
           unsigned long long q64 : 64; };
int main(void){
  struct S s = {0};
  s.u = 0;
  printf("u-1<0 = %d (expect 1)\n", (s.u - 1) < 0);
  printf("u/(int)-1 <0 = %d (expect 1)\n", (s.u - 1)/2 < 0);
  s.c = 0; printf("c-1<0 = %d (expect 1)\n", (s.c - 1) < 0);
  s.sh = 0; printf("sh-1<0 = %d (expect 1)\n", (s.sh - 1) < 0);
  s.q = 0; printf("q-1<0 = %d (expect 0, promotes to ull)\n", (s.q - 1) < 0);
  printf("gen u4: %d (declared unsigned int)\n", _Generic(s.u, int:1, unsigned int:2, default:0));
  printf("gen +u4: %d (expect 1 int)\n", _Generic(+s.u, int:1, unsigned int:2, default:0));
  printf("gen i4: %d (expect 1)\n", _Generic(s.i, int:1, unsigned int:2, default:0));
  printf("gen +i4: %d\n", _Generic(+s.i, int:1, unsigned int:2, default:0));
  printf("gen c7: %d\n", _Generic(s.c, int:1, unsigned int:2, unsigned char:3, default:0));
  printf("gen +c7: %d (expect 1)\n", _Generic(+s.c, int:1, unsigned int:2, default:0));
  printf("gen +sh15: %d (expect 1)\n", _Generic(+s.sh, int:1, unsigned int:2, default:0));
  printf("gen +u32: %d (expect 2)\n", _Generic(+s.u32, int:1, unsigned int:2, default:0));
  printf("gen +b1: %d (expect 1)\n", _Generic(+s.b, int:1, unsigned int:2, default:0));
  printf("sizeof(+c7)=%zu (expect 4)\n", sizeof(+s.c));
  printf("u shift: %d\n", (s.u >> 1) - 1);
  return 0;
}
