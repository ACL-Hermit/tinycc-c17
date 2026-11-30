#include <stdio.h>
/* vla declared in switch body then case jump -> constraint 6.8.4.2p2 */
int main(void){ int n=3; switch(1){ case 1: { int a[n]; a[0]=1; printf("%d\n",a[0]); } break; default: break;} return 0;}
