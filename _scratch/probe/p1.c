#include <stdio.h>
struct S { unsigned int u : 4; int i : 4; unsigned int u32 : 32; _Bool b : 1; unsigned long long q : 40; };
int main(void){
  struct S s = {0};
  printf("sizeof S=%zu\n", sizeof(struct S));
  s.u = 15; s.i = -1; s.u32 = 0xffffffffu; s.b = 1; s.q = 0;
  printf("u-1<0 = %d\n", (s.u - 1) < 0);
  printf("i<0 = %d\n", s.i < 0);
  printf("u32-1<0 = %d\n", (s.u32 - 1) < 0);
  printf("sizeof(+s.u)=%zu sizeof(+s.b)=%zu sizeof(+s.q)=%zu\n", sizeof(+s.u), sizeof(+s.b), sizeof(+s.q));
  printf("generic u: %d\n", _Generic(+s.u, int:1, unsigned int:2, default:0));
  printf("generic u32: %d\n", _Generic(+s.u32, int:1, unsigned int:2, default:0));
  printf("generic b: %d\n", _Generic(+s.b, int:1, unsigned int:2, default:0));
  printf("generic q: %d\n", _Generic(+s.q, int:1, unsigned int:2, long long:3, unsigned long long:4, default:0));
  printf("direct u: %d\n", _Generic(s.u, int:1, unsigned int:2, default:0));
  printf("direct b: %d\n", _Generic(s.b, int:1, unsigned int:2, default:0));
  printf("direct u32: %d\n", _Generic(s.u32, int:1, unsigned int:2, default:0));
  printf("direct q: %d\n", _Generic(s.q, int:1, unsigned int:2, long long:3, unsigned long long:4, default:0));
  printf("direct i: %d\n", _Generic(s.i, int:1, unsigned int:2, default:0));
  s.b = 2; printf("2 -> b=%d\n", s.b);
  s.b = 0; s.b = 3; printf("3 -> b=%d\n", s.b);
  s.b = 0; s.b = -5; printf("-5 -> b=%d\n", s.b);
  s.b = 0; s.b = 0.25; printf("0.25 -> b=%d\n", s.b);
  s.b = 1; s.b += 1; printf("1+=1 -> %d\n", s.b);
  s.b = 1; s.b++; printf("1++ -> %d\n", s.b);
  s.b = 1; s.b |= 2; printf("1|=2 -> %d\n", s.b);
  s.b = 1; s.b ^= 1; printf("1^=1 -> %d\n", s.b);
  return 0;
}
