#include <stdio.h>
static int s(void){ static const char *p = __func__; return p[0]; }
int main(void){ printf("%d\n", s()); return 0; }
