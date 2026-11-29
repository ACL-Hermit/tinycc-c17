#include <stdio.h>
#include <stddef.h>
struct S {
    int a;
    struct { int b; union { int c; long d; }; };
    int e;
};
struct T { union { struct { int x, y; }; struct { long u; }; }; int z; };
static struct S gs = { 1, { 2, { 3 } }, 4 };
static struct S gs2 = { .a=1, .c=30, .e=4 };
static struct S gs3 = { 1, .e = 9 };
struct S gs4 = { .c = 7, .b = 8 };
int main(void){
    printf("%d %d %d %d\n", gs.a, gs.b, gs.c, gs.e);
    printf("%d %d %d %d\n", gs2.a, gs2.b, gs2.c, gs2.e);
    printf("%d %d %d\n", gs3.a, gs3.b, gs3.e);
    printf("%d %d %d\n", gs4.b, gs4.c, gs4.e);
    struct S l = { .c = 5, .e = 6 };
    printf("%d %d %d %d\n", l.a, l.b, l.c, l.e);
    printf("ofs %d %d %d %d\n", (int)offsetof(struct S,a), (int)offsetof(struct S,b),
           (int)offsetof(struct S,c), (int)offsetof(struct S,e));
    printf("size %d %d\n", (int)sizeof(struct S), (int)sizeof(struct T));
    struct T t = { .x=1, .y=2, .z=3 };
    printf("%d %d %d\n", t.x, t.y, t.z);
    struct S *p = &l; p->c = 11; printf("%d\n", p->c);
    return 0;
}
