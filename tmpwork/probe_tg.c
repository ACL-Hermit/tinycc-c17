#include <tgmath.h>
#include <stdio.h>
#include <assert.h>

#define RT(x) _Generic((x), float: 1, double: 2, long double: 3, default: 0)

struct S { int b:3; unsigned u:2; const int cb:2; };

int main(void)
{
    float f = 1.5f; double d = 1.5; long double l = 1.5L;
    const float cf = 1.5f; volatile long double vld = 1.5L;
    struct S s = { 1, 1, 1 };

    printf("pow(1.0f,2)      = %d (want 2)\n", RT(pow(1.0f, 2)));
    printf("pow(2,1.0f)      = %d (want 2)\n", RT(pow(2, 1.0f)));
    printf("fma(1,2.0f,3.0f) = %d (want 2)\n", RT(fma(1, 2.0f, 3.0f)));
    printf("fma(1.0f,2,3.0f) = %d (want 2)\n", RT(fma(1.0f, 2, 3.0f)));
    printf("fma(1.0f,2.0f,3) = %d (want 2)\n", RT(fma(1.0f, 2.0f, 3)));
    printf("fma(1.0f,2.0f,3.0f)=%d (want 1)\n", RT(fma(1.0f, 2.0f, 3.0f)));
    printf("sin(cf)          = %d (want 1)\n", RT(sin(cf)));
    printf("cos(vld)         = %d (want 3)\n", RT(cos(vld)));
    printf("sqrt(s.b)        = %d (want 2)\n", RT(sqrt(s.b)));
    printf("sqrt(s.u)        = %d (want 2)\n", RT(sqrt(s.u)));
    printf("sqrt(s.cb)       = %d (want 2)\n", RT(sqrt(s.cb)));
    printf("pow(s.b, f)      = %d (want 2)\n", RT(pow(s.b, f)));
    printf("atan2(f, s.b)    = %d (want 2)\n", RT(atan2(f, s.b)));
    printf("hypot(s.b, f)    = %d (want 2)\n", RT(hypot(s.b, f)));
    printf("fmod(f, s.b)     = %d (want 2)\n", RT(fmod(f, s.b)));
    printf("copysign(f, s.b) = %d (want 2)\n", RT(copysign(f, s.b)));
    printf("fmax(f, s.b)     = %d (want 2)\n", RT(fmax(f, s.b)));
    printf("nextafter(f, s.b)= %d (want 2)\n", RT(nextafter(f, s.b)));
    printf("remainder(f,s.b) = %d (want 2)\n", RT(remainder(f, s.b)));
    printf("fdim(f, s.b)     = %d (want 2)\n", RT(fdim(f, s.b)));

    /* single evaluation */
    {
        int n = 0; double r;
        r = sin((double)n++);
        printf("sin eval n=%d (want 1)\n", n);
        n = 0; r = fma((double)n++, 1.0, 2.0);
        printf("fma eval n=%d (want 1)\n", n);
        n = 0; r = pow((double)n++, 2.0);
        printf("pow eval n=%d (want 1)\n", n);
        (void)r;
    }
    /* modf must not be a macro */
    {
        double ip;
        double (*fp)(double, double *) = modf;
        double r = fp(2.5, &ip);
        printf("modf via ptr: %g %g\n", r, ip);
        r = modf(3.5, &ip);
        printf("modf call: %g %g\n", r, ip);
    }
    printf("done\n");
    return 0;
}
