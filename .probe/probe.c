#include <stdio.h>
#include <string.h>

static inline const char *si(void) { return __func__; }
inline const char *ii(void) { return __func__; }
static const char *sf(void) { static const char *p = __func__; return p; }
const char *plain(void) { return __func__; }

int main(void)
{
    const char *a = __func__;
    {
        const char *b = __func__;
        printf("identity: %d\n", a == b);
        printf("sizeof:%d\n", (int)sizeof(__func__));
    }
    for (int i = 0; i < 1; i++) {
        const char *c = __func__;
        printf("loop identity: %d\n", a == c);
    }
    if (1) {
        static const char *p = __func__;
        printf("static init: %s\n", p);
    }
    printf("%s %s %s %s\n", si(), ii(), sf(), plain());
    return 0;
}
