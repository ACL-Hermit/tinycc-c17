#include <stdio.h>
int main(void){
#ifdef __STDC_NO_COMPLEX__
  printf("no_complex=%d\n", __STDC_NO_COMPLEX__);
#else
  printf("no_complex=undefined\n");
#endif
  return 0;
}
