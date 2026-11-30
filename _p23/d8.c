#include <stdio.h>
/* declaration immediately after case label, C23-style no braces */
int main(void){ switch(1){ case 1: int y = 7; printf("%d\n", y); } return 0; }
