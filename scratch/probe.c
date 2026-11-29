#include <stdio.h>

static int n;
static int m;
static int i;
static int j;

int main(void)
{
    n = 3; m = 5;
    {
        int a[n][m];
        printf("sizeof(a)=%zu sizeof(a[0])=%zu\n", sizeof(a), sizeof(a[0]));
        i = 0; j = 0;
        printf("sizeof(a[i++])=%zu i=%d\n", sizeof(a[i++]), i);
        i = 0; j = 0;
        printf("sizeof(a[i++][j++])=%zu i=%d j=%d\n", sizeof(a[i++][j++]), i, j);
        n = 10;
        printf("after n=10 sizeof(a)=%zu\n", sizeof(a));
    }
    n = 3;
    i = 0;
    printf("sizeof(int[n++])=%zu n=%d\n", sizeof(int[n++]), n);
    n = 3; i = 0;
    printf("cond sizeof=%d\n", 0 ? (int)sizeof(int[n++]) : 4);
    printf("n=%d\n", n);
    n = 3;
    printf("sizeof(sizeof(int[n++]))=%zu n=%d\n", sizeof(sizeof(int[n++])), n);
    n = 3;
    {
        int (*p)[n];
        int (*q)[n];
        printf("sizeof(p++)=%zu\n", sizeof(p++));
        n = 4;
        printf("sizeof(*q)=%zu\n", sizeof(*q));
    }
    return 0;
}
