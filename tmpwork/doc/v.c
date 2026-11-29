#include <stdio.h>
int main(void){printf("ver=%ld\n",(long)__STDC_VERSION__);
#ifdef __STDC_NO_VLA__
printf("NOVLA=%d\n",__STDC_NO_VLA__);
#endif
return 0;}
