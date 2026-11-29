#include <stdio.h>
#include <stdatomic.h>
int main(void){printf("%zu %zu\n",sizeof(atomic_int),sizeof(atomic_flag));return 0;}
