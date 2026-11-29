#include <stdio.h>
#include <tgmath.h>

#define T(x) _Generic((x), float:1, double:2, long double:3, default:0)

int main(void)
{
    float f = 1.5f; double d = 1.5; long double ld = 1.5L;
    int i = 2; long l = 3;
    printf("sin  %d %d %d\n", T(sin(f)), T(sin(d)), T(sin(ld)));
    printf("sinI %d %d\n", T(sin(i)), T(sin(l)));
    printf("pow  %d %d %d %d\n", T(pow(f,f)), T(pow(f,d)), T(pow(d,ld)), T(pow(i,i)));
    printf("fabs %d %d %d\n", T(fabs(f)), T(fabs(d)), T(fabs(ld)));
    printf("fma  %d %d\n", T(fma(f,f,f)), T(fma(f,d,f)));
    printf("ntow %d %d\n", T(nexttoward(f, ld)), T(nexttoward(d, ld)));
    printf("ldexp %d %d\n", T(ldexp(f,i)), T(ldexp(ld,i)));
    printf("lrint %d %d\n", T(lrint(f)), T(lrint(ld)));
    printf("atan2 %d %d\n", T(atan2(f,f)), T(atan2(d,ld)));
    return 0;
}
