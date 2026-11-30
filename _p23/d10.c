#include <stdio.h>
/* case range gnu ext */
int main(void){int x=5; switch(x){ case 1 ... 4: printf("low\n"); break; case 5 ... 9: printf("mid\n"); break; default: printf("hi\n"); } return 0;}
