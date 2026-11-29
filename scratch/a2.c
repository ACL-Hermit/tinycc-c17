#include <stdio.h>
int __attribute__((aligned(32))) ga;
int gb;
int main(void){ int __attribute__((aligned(32))) la; char p; int lb;
  int __attribute__((aligned(32))) lc;
  printf("ga %%32=%d gb addr=%lu la %%32=%d lc %%32=%d\n", (int)((unsigned long)&ga%32), (unsigned long)&gb, (int)((unsigned long)&la%32), (int)((unsigned long)&lc%32));
  return 0; }
