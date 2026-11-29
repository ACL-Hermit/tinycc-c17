#include <stdio.h>
int main(void){
#ifdef __STDC_NO_COMPLEX__
 printf("nocx=%d\n", __STDC_NO_COMPLEX__);
#endif
#ifdef __STDC_IEC_559_COMPLEX__
 printf("iec559cx=%d\n", __STDC_IEC_559_COMPLEX__);
#endif
 printf("ver=%ld\n", (long)__STDC_VERSION__);
 return 0;
}
