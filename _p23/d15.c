#include <stdio.h>
/* case in nested block of a switch but with its own scope after decl */
int main(void){int i=5; switch(i){ { case 5: printf("five\n"); } break; default: printf("no\n"); } return 0;}
