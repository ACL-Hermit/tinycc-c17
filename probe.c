#include <stdio.h>
int g[10];
int main(void)
{
    int n = 3;
    int a[n];
    int m = n;
    printf("sizeof a=%zu n=%d\n", sizeof a, m);

    /* type name with side effect */
    n = 3;
    printf("sizeof(int[n++]) = %zu, n=%d\n", sizeof(int[n++]), n);

    /* pointer to VLA type name */
    n = 3;
    printf("sizeof(int(*)[n++]) = %zu, n=%d\n", sizeof(int (*)[n++]), n);

    /* sizeof(p++) unevaluated */
    n = 3;
    {
        int (*p)[n] = (void*)g;
        int *q = &n;
        printf("sizeof(p++) = %zu, n=%d, q=%d\n", sizeof(p++), n, *q);
        printf("sizeof(*p++) = %zu, n=%d\n", sizeof(*p++), n);
        printf("p shifted? %d\n", p == (void*)g + 0);
    }
    /* comma */
    n = 3;
    {
        int x = 0;
        printf("sizeof((x++,a)) = %zu x=%d\n", sizeof((x++, a)), x);
    }
    /* typedef VLA */
    n = 3;
    {
        typedef int A[n++];
        printf("typedef n=%d sizeof(A)=%zu\n", n, sizeof(A));
        n = 100;
        printf("after n=100 sizeof(A)=%zu\n", sizeof(A));
    }
    /* 2D VLA */
    n = 3;
    {
        int b[2][n];
        printf("sizeof b=%zu elt=%zu\n", sizeof b, sizeof b[0]);
    }
    return 0;
}
