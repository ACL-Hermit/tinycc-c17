#include <stdio.h>
#include <string.h>
int main(void) {
    { int __func__ = 42; printf("inner=%d\n", __func__); }
    printf("outer='%s'\n", __func__);
    { const char *__func__ = "shadow"; printf("strshadow=%s\n", __func__); }
    return 0;
}
