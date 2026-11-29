#include <stdio.h>
struct S {
    _Bool a : 1;
    _Bool b : 1;
    unsigned c : 3;
    signed d : 3;
    int : 0;
    unsigned e : 1;
};
static void dump(void *p, int n) { int i; for (i = 0; i < n; i++) printf("%02X", ((unsigned char*)p)[i]); printf("\n"); }
int main(void)
{
    struct S s;
    printf("size=%d align=%d\n", (int)sizeof s, (int)_Alignof(struct S));
    s.a = 2; s.b = 0; s.c = 7; s.d = 3; s.e = 5;
    dump(&s, sizeof s);
    printf("%d %d %u %d %u\n", s.a, s.b, s.c, s.d, s.e);
    printf("promote a:%d c:%d d:%d e:%u\n", s.a - 2 < 0, s.c - 8 < 0, s.d - 4 < 0, s.e - 2 < 0);
    printf("sizeof(a+0)=%d\n", (int)sizeof(s.a + 0));
    printf("bool test %d %d %d\n", (int)(s.a == 1), (int)(_Bool)s.c, (int)(s.d + 0));
    return 0;
}
