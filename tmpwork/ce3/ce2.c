#include <stdio.h>
int f(int x){
  switch (x) {
  case 1+2: return 1;
  case 'a'+1: return 2;
  case (int)6.9: return 3;
  case 1<<4: return 4;
  default: return 0;
  }
}
int main(void){
  int i; for (i=-3;i<20;i++) if (f(i)) printf("%d:%d\n", i, f(i));
  return 0;
}
