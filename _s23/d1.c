#include <stdio.h>
int f1(unsigned int u){ switch(u){ case -1: return 1; case 0xFFFFFFFFu: return 2;} return 0;}
int f2(unsigned char c){ switch(c){ case -1: return 1; case 255: return 2;} return 0;}
int f3(long long v){ switch(v){ case 0x100000001LL: return 1; case 1LL: return 2;} return 0;}
int f4(int v){ switch(v){ case 0x100000001LL: return 1; case 1: return 2;} return 0;}
int f5(unsigned u){ switch(u){ case -1: return 1; case 4294967295u: return 2;} return 0;}
int main(void){ printf("%d %d %d %d %d\n", f1(0xFFFFFFFFu), f2(255), f3(1), f4(1), f5(1)); return 0; }
