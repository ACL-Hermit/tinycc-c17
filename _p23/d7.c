#include <stdio.h>
int main(void){int r=0; switch(2){case 1:{void *p=&&L; goto *p;} case 2: r=2; break; L: r=9;} printf("%d\n",r); return 0;}
