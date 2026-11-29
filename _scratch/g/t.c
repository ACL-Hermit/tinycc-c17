#include <stdio.h>
int f(void) { return 0; }
int arr[4];
const int ci = 1;
int * const cp = 0;
volatile int vi;
_Atomic int ai;
int main(void)
{
  int r = 0;
  r += _Generic(ci, int: 1, const int: 2, default: 4);
  r += 10*_Generic(vi, int: 1, volatile int: 3, default: 4);
  r += 100*_Generic(cp, int*: 1, int * const: 5, default: 4);
  r += 1000*_Generic(ai, int: 1, _Atomic int: 6, default: 4);
  r += 10000*_Generic(arr, int*: 1, default: 4);
  r += 100000*_Generic(f, int(*)(void): 1, default: 4);
  printf("%d\n", r);
  return 0;
}
