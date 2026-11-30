#include <stdio.h>
/* nested switch with break targeting inner */
int main(void){int i,j;for(i=0;i<3;i++){switch(i){case 0: for(j=0;j<3;j++){switch(j){case 1: continue; default: printf("%d%d ",i,j);} } break; case 1: printf("I%d ",i); break; default: printf("D%d ",i);}}printf("\n");return 0;}
