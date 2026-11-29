#include <stdio.h>
void f(void){ { int __func__ = 42; printf("%d\n", __func__); } }
int main(void){ f(); return 0; }
