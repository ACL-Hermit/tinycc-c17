#include <tgmath.h>
#include <stdio.h>
#define RT(x) _Generic((x), float: 1, double: 2, long double: 3, default: 0)
int main(void)
{
    float f = 2.0f; double d = 2.0; long double l = 2.0L; int i = 7;
    double (*p)(double) = sin;            /* address of the real function */
    float (*pf)(float) = sinf;
    printf("addr double %d\n", p != 0);
    printf("addr float %d\n", pf != 0);
    printf("nested sqrt(fabs(f)) %d\n", RT(sqrt(fabs(f))));
    printf("nested pow(sqrt(f),i) %d\n", RT(pow(sqrt(f), i)));
    printf("cast (float)exp(d) %d\n", RT(exp((float)d)));
    printf("hex float %d\n", RT(sqrt(0x1p1f)));
    printf("char %d\n", RT(sqrt((char)4)));
    printf("unsigned long long %d\n", RT(sqrt(4ULL)));
    printf("ldexp(int,float?) %d\n", RT(ldexp(f, (int)1)));
    printf("copysign(l,f) %d\n", RT(copysign(l, f)));
    printf("hypot(0,0) %d\n", RT(hypot(0, 0)));
    printf("fmax(f,l) %d\n", RT(fmax(f, l)));
    printf("atof-like %d\n", RT(fmod(f, 1)));
    printf("value %d\n", sqrt(9.0f) == 3.0f);
    return 0;
}
