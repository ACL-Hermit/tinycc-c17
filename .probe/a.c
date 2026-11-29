#include <stdio.h>
#include <string.h>
static int f(void) {
    const char *p = __func__;
    int ok = 1;
    { const char *q = __func__; ok &= p == q; ok &= &__func__[0] == &q[0]; }
    for (int i = 0; i < 1; i++) { ok &= p == __func__; }
    if (1) { ok &= __func__ == p; }
    switch (1) { case 1: ok &= __func__ == p; break; default: break; }
    return ok;
}
static const char *g(void) { static const char *s = __func__; return s; }
int main(void) {
    printf("addr-same=%d sizeof=%zu f='%s' g='%s'\n", f(), sizeof(__func__), __func__, g());
    printf("main-p=%d\n", g() == __func__);
    return 0;
}
