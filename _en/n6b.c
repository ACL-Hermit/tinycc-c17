#include <stdio.h>
enum E { A = (void*)0, B = "x" };
int main(void){ printf("%d %d\n", A, B); return 0; }
