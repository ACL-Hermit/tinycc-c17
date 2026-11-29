#include <stdio.h>
struct F{int n; int a[];};
int main(void){printf("%zu\n",sizeof(struct F));return 0;}
