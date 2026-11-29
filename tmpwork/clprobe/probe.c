#include <stdio.h>

struct S { int a, b; };
struct A2 { int m[2][3]; };
struct U { int k; union { int i; struct { short lo, hi; } s; } u; };
struct W { struct { int x, y; } p, q; };
struct FS { int a; int b[3]; struct { int c; } in; };

static int sum(const int *a, int n){int s=0,i;for(i=0;i<n;i++)s+=a[i];return s;}
static struct S get(void){ return (struct S){ .b = 2, .a = 1 }; }

int main(void)
{
    int i;
    {
        struct A2 v = (struct A2){ .m[1][2] = 7, .m[0][1] = 3 };
        printf("m2d: %d %d %d %d\n", v.m[0][1], v.m[1][2], v.m[0][0], v.m[1][0]);
    }
    {
        int *a = (int []){ [1] = 10, 20, 30, [0] = 5 };
        printf("cont: %d %d %d %d\n", a[0], a[1], a[2], a[3]);
    }
    {
        struct U u = (struct U){ .u.s.hi = 3, .u.s.lo = 1, .k = 9 };
        printf("un: %d %d %d\n", u.k, u.u.s.lo, u.u.s.hi);
    }
    {
        struct W w = (struct W){ .q.y = 4, .p.x = 1, .q.x = 3, .p.y = 2 };
        printf("sib: %d %d %d %d\n", w.p.x, w.p.y, w.q.x, w.q.y);
    }
    {
        struct FS f = (struct FS){ .b[2] = 9, .in.c = 8, .a = 7, .b[0] = 6 };
        printf("fs: %d %d %d %d %d\n", f.a, f.b[0], f.b[1], f.b[2], f.in.c);
    }
    printf("distinct: %d\n", sum((int []){1,2},2) + sum((int []){10,20},2));
    {
        struct S s = get();
        printf("get: %d %d\n", s.a, s.b);
    }
    {
        int r = ((struct S){ .a = 1, .b = 2 }.a += 5) + ((struct S){3,4}).b;
        printf("comma: %d\n", r);
    }
    printf("sizeof: %d %d\n",
           (int)(sizeof (int []){ [5] = 1 } / sizeof (int)),
           (int)(sizeof (struct W){ .q.y = 1 } == sizeof (struct W)));
    {
        int *prev = 0; int same = 0;
        for (i = 0; i < 4; i++) {
            int *p = &(int){ i };
            if (p == prev) same++;
            prev = p;
        }
        printf("loopsame: %d\n", same);
        printf("loopval: %d\n", *prev);
    }
    {
        struct W w = (struct W){ .p = *(struct S*)&(struct S){ 1, 2 }, .q = { 3, 4 } };
        printf("nestlit: %d %d %d %d\n", w.p.x, w.p.y, w.q.x, w.q.y);
    }
    {
        struct A2 v = (struct A2){ .m = { { 1, 2, 3 }, { 4, 5, 6 } }, .m[1][0] = 40 };
        printf("arr: %d %d %d\n", v.m[0][2], v.m[1][0], v.m[1][2]);
    }
    {
        const char *s = (const char *[]){ "ab", "cd" }[1];
        printf("str: %s\n", s);
    }
    {
        struct S *inner = &(struct S){ 5, 6 };
        struct { struct S *p; int z; } *o = &(struct { struct S *p; int z; }){ inner, 7 };
        printf("ptrs: %d %d\n", o->p->x, o->z);
    }
    {
        int k;
        for (k = 0; k < 3; k++) {
            struct S s = (struct S){ .a = k, .b = k + 1 };
            printf("floop %d: %d %d\n", k, s.a, s.b);
        }
    }
    return 0;
}
