#include <stdio.h>
inline int f(void) { return 42; }
extern int g(void);
int main(void) {
    printf("&f=%p g=%p\n", (void*)&f, (void*)g);
    return &f == (int(*)(void))g ? 0 : 1;
}
