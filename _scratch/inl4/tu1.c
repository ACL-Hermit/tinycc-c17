#include "h.h"
extern int printf(const char*,...);
int (*p1)(int,int) = add;
int (*fp1(void))(int,int) { return add; }
int main(void){ printf("%d %d\n", add(2,3), fp1()==p1); return 0; }
