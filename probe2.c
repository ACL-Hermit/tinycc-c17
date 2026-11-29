#include <stdio.h>
int g[100];
int main(void)
{
    size_t sz; int n, x, before;
    int (*p)[3];

    n = 3; sz = sizeof(int[n++]); printf("sizeof(int[n++])       = %zu  n=%d\n", sz, n);
    n = 3; sz = sizeof(int (*)[n++]); printf("sizeof(int(*)[n++])    = %zu  n=%d\n", sz, n);
    n = 3; sz = sizeof(int[n++][5]); printf("sizeof(int[n++][5])    = %zu  n=%d\n", sz, n);

    n = 3; p = (int (*)[3])g; before = (char*)p - (char*)g;
    sz = sizeof(p++); printf("sizeof(p++)            = %zu  off=%d\n", sz, (int)((char*)p-(char*)g));
    p = (int (*)[3])g;
    sz = sizeof(*p++); printf("sizeof(*p++)           = %zu  off=%d\n", sz, (int)((char*)p-(char*)g));
    p = (int (*)[3])g;
    sz = sizeof(*p); printf("sizeof(*p)             = %zu  off=%d\n", sz, (int)((char*)p-(char*)g));

    n = 3; { int a[n]; x = 0; n = 3;
      sz = sizeof(a); printf("sizeof(a) 1D vla       = %zu\n", sz); }
    n = 3; { int a[n]; sz = sizeof a / sizeof a[0]; printf("nelt 1D                = %zu\n", sz); }
    n = 3; { int b[2][n]; sz = sizeof b; printf("sizeof(b) 2D vla       = %zu elt=%zu\n", sz, sizeof b[0]); }
    n = 3; { int b[2][n]; sz = sizeof b / sizeof b[0]; printf("rows                   = %zu\n", sz); }

    n = 3; { int a[n]; x = 0;
      sz = sizeof((x++, a)); printf("sizeof((x++,a))        = %zu  x=%d\n", sz, x); }
    n = 3; { int a[n]; x = 0;
      sz = sizeof(x ? a : a); printf("sizeof(cond vla)       = %zu  x=%d\n", sz, x); }

    n = 3; { typedef int A[n++]; printf("typedef: n=%d\n", n);
      sz = sizeof(A); printf("sizeof(A)              = %zu  n=%d\n", sz, n);
      n = 100; sz = sizeof(A); printf("sizeof(A) after n=100  = %zu\n", sz); }

    n = 3; { int a[n];
      printf("_Generic size_t        = %d\n",
             _Generic(sizeof a, size_t: 1, default: 0)); }

    /* static assert case: sizeof pointer-to-VLA known bound */
    _Static_assert(sizeof(int (*)[4]) == sizeof(void *), "ptr to VLA size");
    return 0;
}
