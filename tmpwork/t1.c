#include <stdio.h>
static int side;
static int f(int n) { side++; return n; }
int main(void) {
    int n = 5, r;
    int a[n];
    r = sizeof a; printf("sizeof a=%d (20) n=%d\n", r, n);
    r = sizeof(int[n]); printf("sizeof(int[n])=%d\n", r);
    r = sizeof(int(*)[n]); printf("sizeof(int(*)[n])=%d (8)\n", r);
    r = sizeof(int[n][n]); printf("nested=%d (100)\n", r);
    r = sizeof(char[n]); printf("char[n]=%d (5)\n", r);
    r = n + sizeof(int[n++]); printf("sizeof(int[n++])=%d n=%d\n", r - n, n);
    r = n + sizeof(int[f(7)]); printf("sizeof(int[f(7)])=%d side=%d\n", r - n, side);
    return 0;
}
