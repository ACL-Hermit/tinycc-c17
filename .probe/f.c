#include <stdio.h>
#include <string.h>
static int f(void) {
    const char *p = __func__;
    { const char *q = __func__; printf("q='%s' p==q:%d addr:%d\n", q, p==q, &__func__[0]==&q[0]); }
    for (int i = 0; i < 1; i++) { printf("for p==__func__:%d\n", p==__func__); }
    if (1) { printf("if p==__func__:%d\n", p==__func__); }
    switch (1) { case 1: printf("switch p==__func__:%d\n", p==__func__); break; default: break; }
    return 0;
}
int main(void){ f(); return 0; }
