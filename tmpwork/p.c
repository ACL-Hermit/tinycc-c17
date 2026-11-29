#include <stdio.h>
int main(void){
#ifdef __STDC_NO_COMPLEX__
 printf("NO_COMPLEX=%d ", __STDC_NO_COMPLEX__);
#endif
#ifdef __STDC_VERSION__
 printf("ver=%ld", __STDC_VERSION__);
#endif
 printf("\n"); return 0;}
