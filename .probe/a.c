#include <stdio.h>
#include <string.h>
static const char *f(void)
{
    const char *p = __func__;
    { const char *q = __func__; if (p != q) printf("mismatch1\n"); }
    if (__func__[0] != 'f') printf("bad\n");
    return p;
}
int main(void){
    printf("%s %s\n", f(), __func__);
    printf("sizeof=%d\n", (int)sizeof(__func__));
    static const char *sp = __func__;
    printf("static init %s\n", sp);
    return 0;
}
