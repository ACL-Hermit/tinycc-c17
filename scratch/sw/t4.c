#include <stdio.h>
int f(long long x){ switch(x){ case 0x7fffffffffffffffLL: return 1; case (long long)0x8000000000000000ULL: return 2; case 0: return 3;} return 0; }
int main(){ printf("%d %d %d\n", f(0x7fffffffffffffffLL), f((long long)0x8000000000000000ULL), f(0)); return 0; }
