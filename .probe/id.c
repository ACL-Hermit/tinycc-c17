#include <stdio.h>
int main(void){
  const char *a = __func__;
  { const char *b = __func__; printf("nested same: %d\n", a==b); }
  for(int i=0;i<1;i++){ const char *c=__func__; printf("loop same: %d\n", a==c); }
  printf("sizeof: %d %d\n",(int)sizeof(__func__),(int)sizeof("main"));
  printf("concat: %s\n", "pre" __func__);
  return 0;
}
