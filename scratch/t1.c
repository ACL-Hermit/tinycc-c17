#include <stdio.h>
#include <tgmath.h>

int main(void)
{
    float f = 0.5f;
    double d = 0.5;
    long double ld = 0.5L;
    printf("f=%d d=%d ld=%d\n",
           _Generic(sin(f), float:1, double:2, long double:3),
           _Generic(sin(d), float:1, double:2, long double:3),
           _Generic(sin(ld), float:1, double:2, long double:3));
    (void)d; (void)ld;
    return 0;
}
