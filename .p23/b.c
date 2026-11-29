#include <stdio.h>
int main(void){
  long long v = -1;
  switch (v) { case 0 ... 10: puts("0..10"); break; case -5 ... -2: puts("-5..-2"); break; default: puts("def"); }
  unsigned u = 4000000000u;
  switch (u) { case 3000000000u ... 4200000000u: puts("range hit"); break; default: puts("udef"); }
  int n = 5;
  switch (n) { case 10 ... 1: puts("empty range taken?"); break; default: puts("empty ok"); }
  return 0;
}
