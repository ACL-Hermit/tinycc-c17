#include <stdio.h>
#include <stddef.h>

int n = 3;
void pf(int n, int a[n]) { printf("pf sizeof(a)=%d\n", (int)sizeof(a)); }
void pg(int n, int a[][n]) { printf("pg sizeof(a)=%d sizeof(*a)=%d\n", (int)sizeof(a), (int)sizeof(*a)); }

int main(void)
{
    int v[n];
    int n2 = 4;
    int m[n2][n];
    int i = 0, j = 0;
    printf("v=%d m=%d\n", (int)sizeof(v), (int)sizeof(m));
    n2 = 10;
    printf("v2=%d m2=%d\n", (int)sizeof(v), (int)sizeof(m));
    int a = 2, b = 5;
    printf("sizeof(int[a++][b++])=%d a=%d b=%d\n", (int)sizeof(int[a++][b++]), a, b);
    int k = 1;
    printf("sizeof(int[k++])=%d k=%d\n", (int)sizeof(int[k++]), k);
    int c = 1;
    printf("sizeof(int(*)[c++])=%d c=%d\n", (int)sizeof(int (*)[c++]), c);
    int w = 3;
    int v2[w][w];
    int x = 0, y = 0;
    printf("sizeof(v2[x++])=%d x=%d y=%d\n", (int)sizeof(v2[x++]), x, y);
    x = y = 0;
    printf("sizeof(v2[x++][y++])=%d x=%d y=%d\n", (int)sizeof(v2[x++][y++]), x, y);
    int q = 3;
    typedef int vt[q];
    q = 10;
    printf("vt=%d\n", (int)sizeof(vt));
    int z = 5;
    int (*p)[z] = 0;
    printf("p=%d *p=%d **p=%d\n", (int)sizeof(p), (int)sizeof(*p), (int)sizeof(**p));
    int s = 2;
    printf("p++ sizeof=%d s=%d\n", (int)sizeof(p++), s);
    pf(3, 0);
    pg(3, 0);
    printf("size_t=%d\n", (int)sizeof(size_t));
    return 0;
}
