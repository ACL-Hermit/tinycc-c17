#include "h.h"
extern inline int add(int a, int b);
int (*fp2(void))(int,int) { return add; }
