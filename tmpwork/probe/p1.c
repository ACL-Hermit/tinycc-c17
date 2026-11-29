#include <stdalign.h>
#include <stdio.h>
#include <stddef.h>

_Alignas(64) int g1;
alignas(128) int g2;
struct S { char c; _Alignas(32) int m; };
struct T { _Alignas(16) char c; };
int main(void) {
    alignas(64) int l1;
    printf("g1 align=%d g2 align=%d\n", (int)alignof(g1), (int)alignof(g2));
    printf("S m off=%d size=%d align=%d\n", (int)offsetof(struct S, m), (int)sizeof(struct S), (int)alignof(struct S));
    printf("T size=%d align=%d\n", (int)sizeof(struct T), (int)alignof(struct T));
    printf("l1 align=%d\n", (int)alignof(l1));
    printf("sizeof alignof=%d\n", (int)sizeof(alignof(int)));
    printf("defined=%d %d\n", __alignas_is_defined, __alignof_is_defined);
    return 0;
}
