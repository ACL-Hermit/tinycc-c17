#include <tgmath.h>
#include <stdio.h>

#define RT(x) _Generic((x), float: 1, double: 2, long double: 3, default: 0)

int main(void)
{
    float a[4] = { 1.0f, 2.0f, 3.0f, 4.0f };
    double b[4] = { 1.0, 2.0, 3.0, 4.0 };
    long double c[4] = { 1.0L, 2.0L, 3.0L, 4.0L };
    int i = 0, j = 0, k = 0;
    int e = 0, q = 0;

    printf("fabs(a[i++]) -> %d i=%d\n", RT(fabs(a[i++])), i);
    i = j = 0;
    printf("fmax(a[i++],b[j++]) -> %d i=%d j=%d\n", RT(fmax(a[i++], b[j++])), i, j);
    i = j = k = 0;
    printf("fma(a[i++],b[j++],c[k++]) -> %d i=%d j=%d k=%d\n",
           RT(fma(a[i++], b[j++], c[k++])), i, j, k);
    printf("ilogb(int) -> int %d\n", _Generic(ilogb(3), int: 1, default: 0));
    printf("lrint(int) -> long %d\n", _Generic(lrint(3), long: 1, default: 0));
    printf("llround(int) -> llong %d\n", _Generic(llround(3), long long: 1, default: 0));
    printf("scalbln(1.0f,2L) -> %d\n", (int)sizeof(scalbln(1.0f, 2L)));
    printf("ldexp(1.0f,2) -> %d\n", RT(ldexp(1.0f, 2)));
    printf("frexp RT %d\n", RT(frexp(1.0f, &e)));
    printf("remquo RT %d\n", RT(remquo(5.0f, 2.0f, &q)));
    printf("nexttoward RT %d\n", RT(nexttoward(1.0f, 2.0L)));
    printf("lround(int) -> long %d\n", _Generic(lround(3), long: 1, default: 0));
    printf("fabs(-1) RT %d\n", RT(fabs(-1)));
    return 0;
}
