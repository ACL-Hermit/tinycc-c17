#include <stdio.h>
int main(void){int x=1; switch(x){ case 3: printf("3\n"); if(0){ case 4: printf("4\n"); } break; default: printf("d\n");} return 0;}
