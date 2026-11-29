#include <stdio.h>
struct S {
    int a;
    struct { int b; };
    union { int c; float d; };
};
int main(void){
    struct S s;
    s.a=1; s.b=2; s.c=3;
    printf("%d %d %d %d\n", s.a, s.b, s.c, (int)sizeof(struct S));
    struct S t = { .a=4, .b=5, .c=6 };
    printf("%d %d %d\n", t.a, t.b, t.c);
    struct S u = { 1, 2, 3 };
    printf("%d %d %d\n", u.a, u.b, u.c);
    return 0;
}
