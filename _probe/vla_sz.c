#include <stdio.h>
#include <stddef.h>

static int calls = 0;
static int f(void) { calls++; return 2; }
static int g(void) { calls++; return 3; }

static size_t s1(int m, int nn, int a[m][nn]) { return sizeof(a); }
static size_t s2(int m, int nn, int a[m][nn]) { return sizeof(*a); }
static size_t s3(int nn, int a[nn]) { return sizeof(a); }
static size_t s4(int m, int nn, int (*p)[nn]) { return sizeof(*p); }
static size_t s5(int m, int nn, int (*p)[nn]) { return sizeof(p); }

int main(void)
{
    int n = 3;
    int vla[n];
    int vla2d[n][n+1];
    int i = 0;
    printf("sizeof(vla)=%d\n", (int)sizeof(vla));
    printf("sizeof(vla2d)=%d\n", (int)sizeof(vla2d));
    printf("sizeof(vla2d[0])=%d\n", (int)sizeof(vla2d[0]));
    printf("sizeof(int[n])=%d\n", (int)sizeof(int[n]));

    n = 0;
    printf("side1=%d n=%d\n", (int)sizeof(int[n++]), n);
    calls = 0;
    printf("side2=%d calls=%d\n", (int)sizeof(int[f()][g()]), calls);

    i = 0;
    printf("expr1=%d i=%d\n", (int)sizeof(vla[i++]), i);
    i = 0;
    printf("expr2=%d i=%d\n", (int)sizeof(vla2d[i++]), i);
    i = 0;
    printf("expr3=%d i=%d\n", (int)sizeof(vla2d[0][i++]), i);

    {
        int (*p)[n] = 0;
        printf("sizeof(p)=%d sizeof(*p)=%d\n", (int)sizeof(p), (int)sizeof(*p));
    }
    printf("sizeof(f())=%d calls=%d\n", (int)sizeof(f()), calls);
    printf("const-p=%d\n", (int)(0 ? sizeof(int[n++]) : 1));
    printf("n=%d\n", n);

    printf("s1=%d s2=%d s3=%d s4=%d s5=%d\n",
           (int)s1(2, 5, 0), (int)s2(2, 5, 0), (int)s3(5, 0),
           (int)s4(2, 5, 0), (int)s5(2, 5, 0));

    {
        int m = 3;
        typedef int vt[m++];
        printf("typedef m=%d\n", m);
        m = 10;
        printf("sizeof(vt)=%d m=%d\n", (int)sizeof(vt), m);
    }
    {
        int m = 3;
        typedef int (*vpt)[m++];
        printf("typedef2 m=%d\n", m);
        m = 10;
        {
            vpt p = 0;
            printf("sizeof(*p)=%d m=%d\n", (int)sizeof(*p), m);
        }
    }
    printf("generic=%d\n", _Generic(sizeof(vla), size_t: 1, default: 0));
    return 0;
}
