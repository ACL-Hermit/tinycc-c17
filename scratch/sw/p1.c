#include <stdio.h>
/* Duff's device */
void duff(char *to, char *from, int count)
{
    int n = (count + 7) / 8;
    switch (count % 8) {
    case 0: do { *to++ = *from++;
    case 7:      *to++ = *from++;
    case 6:      *to++ = *from++;
    case 5:      *to++ = *from++;
    case 4:      *to++ = *from++;
    case 3:      *to++ = *from++;
    case 2:      *to++ = *from++;
    case 1:      *to++ = *from++;
            } while (--n > 0);
    }
}
static int sub(int x)
{
    switch (x) {
    case 1: { int a = 10; return a; }
    case 2: { int b = 20; return b; }
    }
    return -1;
}
int main(void)
{
    char b[20]; int i;
    for (i=0;i<20;i++) b[i]='.';
    duff(b, "0123456789abcdef", 13);
    printf("%.13s\n", b);
    printf("%d %d %d\n", sub(1), sub(2), sub(3));
    /* nested switch, break binds to inner */
    {
        int r = 0, j;
        for (j = 0; j < 2; j++)
            switch (j) {
            case 0:
                switch (j + 1) { case 1: r += 10; break; default: r += 100; }
                r += 1;
                break;
            default: r += 2;
            }
        printf("r=%d\n", r);
    }
    /* case ranges */
    {
        int k, s = 0;
        for (k = 'a'; k <= 'e'; k++)
            switch (k) {
            case 'a' ... 'c': s += 1; break;
            case 'd': s += 10; break;
            default: s += 100;
            }
        printf("s=%d\n", s);
    }
    return 0;
}
