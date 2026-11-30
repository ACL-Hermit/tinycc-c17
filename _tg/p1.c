#include <tgmath.h>
#include <stdio.h>
#include <stdlib.h>

#define RT(x) _Generic((x), float: 1, double: 2, long double: 3, default: 0)

int main(void)
{
    float f = 2.0f; double d = 2.0; long double l = 2.0L; int i = 2;

    printf("sqrt %d %d %d %d\n", RT(sqrt(f)), RT(sqrt(d)), RT(sqrt(l)), RT(sqrt(i)));
    /* every 7.25p5 macro must be callable and dispatch by first arg */
    printf("ldexp %d %d %d\n", RT(ldexp(f,1)), RT(ldexp(d,1)), RT(ldexp(l,1)));
    printf("scalbn %d %d %d\n", RT(scalbn(f,1)), RT(scalbn(d,1)), RT(scalbn(l,1)));
    printf("scalbln %d %d %d\n", RT(scalbln(f,1L)), RT(scalbln(d,1L)), RT(scalbln(l,1L)));
    printf("frexp %d %d %d\n", RT(frexp(f,&i)), RT(frexp(d,&i)), RT(frexp(l,&i)));
    printf("nexttoward %d %d %d\n", RT(nexttoward(f,l)), RT(nexttoward(d,l)), RT(nexttoward(l,l)));
    printf("logb %d %d %d\n", RT(logb(f)), RT(logb(d)), RT(logb(l)));
    printf("ilogb %d %d %d\n", RT(ilogb(f)), RT(ilogb(d)), RT(ilogb(l)));
    printf("lrint %d %d %d\n", RT(lrint(f)), RT(lrint(d)), RT(lrint(l)));
    printf("llround %d %d %d\n", RT(llround(f)), RT(llround(d)), RT(llround(l)));
    printf("rint %d %d %d\n", RT(rint(f)), RT(rint(d)), RT(rint(l)));
    printf("tgamma %d %d %d\n", RT(tgamma(f)), RT(tgamma(d)), RT(tgamma(l)));
    printf("lgamma %d %d %d\n", RT(lgamma(f)), RT(lgamma(d)), RT(lgamma(l)));
    printf("nearbyint %d %d %d\n", RT(nearbyint(f)), RT(nearbyint(d)), RT(nearbyint(l)));
    printf("erf %d %d %d\n", RT(erf(f)), RT(erf(d)), RT(erf(l)));
    printf("cbrt %d %d %d\n", RT(cbrt(f)), RT(cbrt(d)), RT(cbrt(l)));
    printf("expm1 %d %d %d\n", RT(expm1(f)), RT(expm1(d)), RT(expm1(l)));
    printf("fma %d %d %d\n", RT(fma(f,f,f)), RT(fma(d,d,d)), RT(fma(l,l,l)));
    printf("remquo %d %d %d\n", RT(remquo(f,f,&i)), RT(remquo(d,d,&i)), RT(remquo(l,l,&i)));
    printf("pow mixed %d %d %d %d\n", RT(pow(f,d)), RT(pow(f,l)), RT(pow(d,l)), RT(pow(i,f)));
    printf("ldexp int x %d\n", RT(ldexp(i, 2)));
    printf("scalbn (unsigned) %d\n", RT(scalbn((unsigned)2, 2)));
    printf("fmax int,int %d\n", RT(fmax(1,2)));
    printf("fabs long %d\n", RT(fabs(2L)));
    return 0;
}
