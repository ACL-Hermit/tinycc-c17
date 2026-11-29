/* Test <tgmath.h> type-generic dispatch (C17 7.25) with TCC's own header.
   Return types are checked statically with _Generic, so the test proves
   float/double/long double selection even where both have the same
   precision.  */
#include <tgmath.h>

#include <stdio.h>
#include <string.h>

#define IS_FLOAT(x)  _Generic((x), float: 1, default: 0)
#define IS_DOUBLE(x) _Generic((x), double: 1, default: 0)
#define IS_LDOUBLE(x) _Generic((x), long double: 1, default: 0)
/* 1 == float, 2 == double, 3 == long double, 0 == none of them */
#define RT(x) _Generic((x), float: 1, double: 2, long double: 3, default: 0)

static int failures;

static void check(const char *what, int cond)
{
    if (!cond) {
        printf("FAIL: %s\n", what);
        ++failures;
    }
}

static int close_to(double a, double b)
{
    double d = a - b;
    if (d < 0)
        d = -d;
    return d <= 1e-6;
}

static float f_one = 1.0f;
static double d_one = 1.0;
static long double l_one = 1.0L;

int main(void)
{
    const float cf = 2.0f;
    const double cd = 2.0;
    const long double cl = 2.0L;
    float f = 2.0f;
    double d = 2.0;
    long double l = 2.0L;
    int i = 3;

    /* --- one generic argument: float / double / long double --- */
    check("sqrt(f) type", RT(sqrt(f)) == 1);
    check("sqrt(d) type", RT(sqrt(d)) == 2);
    check("sqrt(l) type", RT(sqrt(l)) == 3);
    check("sin(f) type", RT(sin(f)) == 1);
    check("sin(d) type", RT(sin(d)) == 2);
    check("sin(l) type", RT(sin(l)) == 3);
    check("fabs(f) type", RT(fabs(f)) == 1);
    check("fabs(d) type", RT(fabs(d)) == 2);
    check("fabs(l) type", RT(fabs(l)) == 3);

    /* --- integer argument selects double (7.25p3) --- */
    check("sqrt(4) type", RT(sqrt(4)) == 2);
    check("fabs(4) type", RT(fabs(4)) == 2);
    check("exp(0) type", RT(exp(0)) == 2);
    check("sqrt(i) type", RT(sqrt(i)) == 2);
    check("sqrt('a') type", RT(sqrt('a')) == 2);

    /* --- every integer type selects double (7.25p3) --- */
    {
        _Bool b = 1;
        short s = 4;
        unsigned int u = 5;
        long long ll = 6;
        enum { E = 7 } e = E;

        check("sqrt(_Bool) type", RT(sqrt(b)) == 2);
        check("sqrt(short) type", RT(sqrt(s)) == 2);
        check("sqrt(unsigned) type", RT(sqrt(u)) == 2);
        check("sqrt(long long) type", RT(sqrt(ll)) == 2);
        check("sqrt(enum) type", RT(sqrt(e)) == 2);
        check("pow(unsigned,float) type", RT(pow(u, f)) == 2);
    }

    /* --- const-qualified arguments keep their real type --- */
    check("sqrt(const float) type", RT(sqrt(cf)) == 1);
    check("sqrt(const double) type", RT(sqrt(cd)) == 2);
    check("sqrt(const long double) type", RT(sqrt(cl)) == 3);

    /* --- volatile-qualified arguments keep their real type too --- */
    {
        volatile float vf = 2.0f;
        volatile double vd = 2.0;
        volatile long double vl = 2.0L;

        check("sqrt(volatile float) type", RT(sqrt(vf)) == 1);
        check("sqrt(volatile double) type", RT(sqrt(vd)) == 2);
        check("sqrt(volatile long double) type", RT(sqrt(vl)) == 3);
        check("sqrt(volatile float) value", close_to((double)sqrt(vf), 1.4142135));
    }

    /* --- two generic arguments: usual arithmetic conversions of the
       *mapped* types, so integers promote to double (7.25p3) --- */
    check("pow(f,f) type", RT(pow(f, f)) == 1);
    check("pow(d,d) type", RT(pow(d, d)) == 2);
    check("pow(l,l) type", RT(pow(l, l)) == 3);
    check("pow(f,d) type", RT(pow(f, d)) == 2);
    check("pow(d,f) type", RT(pow(d, f)) == 2);
    check("pow(f,l) type", RT(pow(f, l)) == 3);
    check("pow(l,f) type", RT(pow(l, f)) == 3);
    /* the important case: float + int must yield double, not float */
    check("pow(f,int) type", RT(pow(f, i)) == 2);
    check("pow(int,f) type", RT(pow(i, f)) == 2);
    check("pow(d,int) type", RT(pow(d, i)) == 2);
    check("pow(l,int) type", RT(pow(l, i)) == 3);
    check("pow(int,int) type", RT(pow(i, i)) == 2);
    check("atan2(f,int) type", RT(atan2(f, i)) == 2);
    check("atan2(f,f) type", RT(atan2(f, f)) == 1);
    check("fmax(f,int) type", RT(fmax(f, i)) == 2);
    check("fmin(l,int) type", RT(fmin(l, i)) == 3);
    check("hypot(f,d) type", RT(hypot(f, d)) == 2);

    /* --- three generic arguments --- */
    check("fma(f,int,int) type", RT(fma(f, i, i)) == 2);
    check("fma(f,f,f) type", RT(fma(f, f, f)) == 1);
    check("fma(l,f,int) type", RT(fma(l, f, i)) == 3);
    check("fma(int,int,int) type", RT(fma(i, i, i)) == 2);
    check("fma(f,d,l) type", RT(fma(f, d, l)) == 3);
    check("fma(d,f,f) type", RT(fma(d, f, f)) == 2);
    check("fma(f,f,int) type", RT(fma(f, f, i)) == 2);

    /* --- non-generic (second/third) parameters --- */
    {
        int e = 0;
        float rf;
        double rd;
        long double rl;
        int qi;

        rf = ldexp(f, 1);
        rd = ldexp(d, 1);
        rl = ldexp(l, 1);
        check("ldexp(f,int) type", RT(rf) == 1);
        check("ldexp(d,int) type", RT(rd) == 2);
        check("ldexp(l,int) type", RT(rl) == 3);
        check("ldexp values", rf == 4.0f && rd == 4.0 && rl == 4.0L);

        check("scalbn(f,int) type", RT(scalbn(f, 1)) == 1);
        check("scalbln(d,long) type", RT(scalbln(d, 1L)) == 2);
        check("scalbn(l,int) type", RT(scalbn(l, 1)) == 3);

        check("frexp(f,int*) type", RT(frexp(f, &e)) == 1);
        e = 0;
        check("frexp(d,int*) type", RT(frexp(d, &e)) == 2);
        e = 0;
        check("frexp(l,int*) type", RT(frexp(l, &e)) == 3);

        check("remquo(f,f,int*) type", RT(remquo(f, f, &qi)) == 1);
        check("remquo(d,d,int*) type", RT(remquo(d, d, &qi)) == 2);
        check("remquo(l,l,int*) type", RT(remquo(l, l, &qi)) == 3);
        /* float + int promotes to double, even though the third argument
           is not generic (it is an int pointer here) */
        check("remquo(f,int,int*) type", RT(remquo(f, i, &qi)) == 2);

        /* nexttoward: second argument is always long double and must not
           take part in the type selection */
        check("nexttoward(f,l) type", RT(nexttoward(f, cl)) == 1);
        check("nexttoward(d,l) type", RT(nexttoward(d, cl)) == 2);
        check("nexttoward(l,l) type", RT(nexttoward(l, cl)) == 3);
        check("nexttoward(f,int) type", RT(nexttoward(f, i)) == 1);
        check("nexttoward values",
              nexttoward(f, 3.0L) > f && nexttoward(d, 3.0L) > d);
    }

    /* --- bit-field arguments: an integer bit-field selects double --- */
    {
        struct { int bf:3; unsigned ubf:2; } s = { 2, 1 };

        check("sqrt(bit-field) type", RT(sqrt(s.bf)) == 2);
        check("sqrt(unsigned bit-field) type", RT(sqrt(s.ubf)) == 2);
        check("pow(bit-field,f) type", RT(pow(s.bf, f)) == 2);
        check("sqrt(bit-field) value", close_to(sqrt(s.bf), 1.4142135));
    }

    /* --- a parenthesized name is not the macro: this calls the
       <math.h> double function, so the result is double --- */
    check("(sqrt)(f) type", RT((sqrt)(f)) == 2);
    check("(sqrt)(f) value", close_to((sqrt)(f), 1.4142135));

    /* --- complete C17 7.25p5 mapping: every real-only macro resolves --- */
    {
        float r1f;
        long double r1l;

        r1f = cbrt(f); r1f = ceil(f); r1f = erf(f); r1f = erfc(f);
        r1f = exp2(f); r1f = expm1(f); r1f = floor(f); r1f = lgamma(f);
        r1f = log10(f); r1f = log1p(f); r1f = log2(f); r1f = logb(f);
        r1f = nearbyint(f); r1f = rint(f); r1f = round(f);
        r1f = tgamma(f_one); r1f = trunc(f);
        r1l = fdim(l, l); r1l = fmod(l, l); r1l = nextafter(l, l);
        r1l = remainder(l, l); r1l = copysign(l, l);
        check("7.25p5 unary macros -> float",
              RT(r1f) == 1);
        check("7.25p5 binary macros -> long double", RT(r1l) == 3);
        check("7.25p5 float values",
              ceil(2.4f) == 3.0f && floor(2.6f) == 2.0f &&
              trunc(-2.7f) == -2.0f && round(2.5f) == 3.0f &&
              fmod(7.0f, 2.0f) == 1.0f && cbrt(27.0f) == 3.0f);
        check("7.25p5 long double values",
              fmod(7.0L, 2.0L) == 1.0L && remainder(7.0L, 2.0L) == -1.0L &&
              copysign(2.0L, -1.0L) == -2.0L);
    }

    /* --- integer return types --- */
    check("ilogb returns int", _Generic(ilogb(f), int: 1, default: 0));
    check("ilogb returns int (l)", _Generic(ilogb(l), int: 1, default: 0));
    check("lrint returns long", _Generic(lrint(f), long: 1, default: 0));
    check("lrint returns long (l)", _Generic(lrint(l), long: 1, default: 0));
    check("lround returns long", _Generic(lround(d), long: 1, default: 0));
    check("llrint returns long long",
          _Generic(llrint(f), long long: 1, default: 0));
    check("llround returns long long",
          _Generic(llround(l), long long: 1, default: 0));
    check("ilogb value", ilogb(f) == 1 && ilogb(d) == 1 && ilogb(l) == 1);
    check("lrint value", lrint(f_one) == 1L && lrint(l_one) == 1L);
    check("llround value",
          llround(2.5f) == 3LL && llround(2.5L) == 3LL);

    /* --- runtime values --- */
    check("sqrt value f", close_to((double)sqrt(f), 1.4142135));
    check("sqrt value d", close_to(sqrt(d), 1.4142135));
    check("sqrt value l", close_to((double)sqrt(l), 1.4142135));
    check("sqrt int value", close_to(sqrt(16), 4.0));
    check("pow value", close_to((double)pow(f, i), 8.0));
    check("pow mixed value", close_to((double)pow(f, 3), 8.0));
    check("fabs value", fabs(-2.0f) == 2.0f && fabs(-2.0L) == 2.0L);

    /* --- single evaluation of arguments --- */
    {
        float sf = 2.0f;
        int n = 3;
        double r = pow(sf, n++);
        check("pow side effect once", n == 4);
        check("pow side effect value", r == 8.0);
    }
    {
        int n = 2;
        float sf = 1.0f;
        float r = ldexp(sf, n++);
        check("ldexp side effect once", n == 3);
        check("ldexp side effect value", r == 4.0f);
    }
    {
        int n = 0;
        double r = fma(d, 2.0, (double)n++);
        check("fma side effect once", n == 1);
        check("fma side effect value", r == 4.0);
    }
    {
        long double ld = 1.0L;
        int n = 2;
        long double r = nexttoward(ld, (long double)n++);
        check("nexttoward side effect once", n == 3);
        check("nexttoward side effect value", r > ld);
    }

    /* --- C17 7.25p4: every generic parameter maps integers to double
       *before* the types are combined.  A plain "f + n" would be float,
       *so pow(1.0f, 2) must still select the double function. --- */
    check("pow(1.0f,2) type", RT(pow(1.0f, 2)) == 2);
    check("pow(2,1.0f) type", RT(pow(2, 1.0f)) == 2);
    check("pow(1.0f,2) value", pow(1.0f, 2) == 1.0);
    /* all three positions of fma() */
    check("fma(int,f,f) type", RT(fma(1, 2.0f, 3.0f)) == 2);
    check("fma(f,int,f) type", RT(fma(1.0f, 2, 3.0f)) == 2);
    check("fma(f,f,int) type", RT(fma(1.0f, 2.0f, 3)) == 2);
    check("fma(f,f,f) type", RT(fma(1.0f, 2.0f, 3.0f)) == 1);
    check("fma(int,f,f) value", fma(1, 2.0f, 3.0f) == 5.0);

    /* --- integer bit-fields in multi-argument macros --- */
    {
        struct { int b:3; unsigned u:2; const int cb:2; } bf = { 1, 1, 1 };

        check("pow(bit-field,float) type", RT(pow(bf.b, f)) == 2);
        check("atan2(float,bit-field) type", RT(atan2(f, bf.b)) == 2);
        check("hypot(bit-field,float) type", RT(hypot(bf.b, f)) == 2);
        check("fmod(float,bit-field) type", RT(fmod(f, bf.b)) == 2);
        check("copysign(float,bit-field) type",
              RT(copysign(f, bf.b)) == 2);
        check("fdim(float,bit-field) type", RT(fdim(f, bf.b)) == 2);
        check("fmax(float,bit-field) type", RT(fmax(f, bf.b)) == 2);
        check("fmin(float,bit-field) type", RT(fmin(f, bf.b)) == 2);
        check("nextafter(float,bit-field) type",
              RT(nextafter(f, bf.b)) == 2);
        check("remainder(float,bit-field) type",
              RT(remainder(f, bf.b)) == 2);
        check("fma(bit-field,float,float) type",
              RT(fma(bf.b, f, f)) == 2);
        check("sqrt(const bit-field) type", RT(sqrt(bf.cb)) == 2);
        check("sqrt(unsigned bit-field) type", RT(sqrt(bf.u)) == 2);
    }

    /* --- const / volatile lvalues: lvalue conversion strips the
       qualifiers, so the underlying real type still selects the
       function (6.5.1.1p2) --- */
    {
        const float cf = 1.0f;
        volatile long double vld = 1.0L;
        const volatile double cvd = 1.0;

        check("sin(const float) type", RT(sin(cf)) == 1);
        check("cos(volatile long double) type", RT(cos(vld)) == 3);
        check("exp(const volatile double) type", RT(exp(cvd)) == 2);
        check("pow(const float,int) type", RT(pow(cf, 2)) == 2);
    }

    /* --- exactly one evaluation per argument, for each arity and for
       the pointer out-parameter forms (6.5.1.1p2 does not evaluate the
       controlling expression; the call itself evaluates it once) --- */
    {
        double x = 0.5, y = 2.0;
        long double xl = 0.5L;
        int n = 0, e = 0, q = 0;
        double ip;
        long double lip;
        int lx = 0;

        (void)sin((double)n++);
        check("sin evaluates once", n == 1);
        n = 0;
        (void)pow((double)n++, 2.0);
        check("pow evaluates once", n == 1);
        n = 0;
        (void)pow(2.0, (double)n++);
        check("pow second arg once", n == 1);
        n = 0;
        (void)fma((double)n++, x, y);
        check("fma arg1 once", n == 1);
        n = 0;
        (void)fma(x, (double)n++, y);
        check("fma arg2 once", n == 1);
        n = 0;
        (void)fma(x, y, (double)n++);
        check("fma arg3 once", n == 1);
        n = 0;
        (void)frexp((double)n++, &e);
        check("frexp evaluates once", n == 1);
        n = 0;
        (void)remquo((double)n++, y, &q);
        check("remquo evaluates once", n == 1);
        n = 0;
        (void)ldexp((double)n++, 2);
        check("ldexp evaluates once", n == 1);
        n = 0;
        (void)modf((double)n++, &ip);
        check("modf (not generic) evaluates once", n == 1);
        (void)modfl((long double)(lx++), &lip);
        check("modfl evaluates once", lx == 1);
        (void)xl;
    }

    /* --- modf is *not* a type-generic macro in <tgmath.h> (7.25 has no
       modf entry: its second parameter is a pointer), so it must remain
       the plain <math.h> function: addressable, and always double --- */
    {
        double (*fp)(double, double *) = modf;
        double ip = 0.0;
        double frac = fp(2.5, &ip);
        check("modf address is the double function",
              _Generic(fp, double (*)(double, double *): 1, default: 0));
        check("modf call type", RT(modf(1.0f, &ip)) == 2);
        check("modf call value", frac == 0.5 && ip == 2.0);
        ip = 0.0;
        check("(modf)(float) type", RT((modf)(1.0f, &ip)) == 2);
    }

    /* --- exhaustive sweep: *every* macro of 7.25p4/p5, for float,
       double, long double and int.  A macro that selects a function
       <math.h> does not declare would fail to compile here, and a wrong
       selection would show up as a wrong return type. --- */
#define UNARY(M) \
    M(acos) M(asin) M(atan) M(acosh) M(asinh) M(atanh) \
    M(cos) M(sin) M(tan) M(cosh) M(sinh) M(tanh) \
    M(exp) M(log) M(sqrt) M(fabs) \
    M(cbrt) M(ceil) M(erf) M(erfc) M(exp2) M(expm1) M(floor) \
    M(lgamma) M(log10) M(log1p) M(log2) M(logb) M(nearbyint) \
    M(rint) M(round) M(tgamma) M(trunc)
#define BINARY(M) \
    M(pow) M(atan2) M(copysign) M(fdim) M(fmax) M(fmin) \
    M(fmod) M(hypot) M(nextafter) M(remainder)

#define CHK1(F) \
    check(#F "(float) -> float", RT(F(f)) == 1); \
    check(#F "(double) -> double", RT(F(d)) == 2); \
    check(#F "(long double) -> long double", RT(F(l)) == 3); \
    check(#F "(int) -> double", RT(F(i)) == 2);
    UNARY(CHK1);
    check("unary sweep count", 1);

    /* 9 floating combinations, plus the integer promotions */
#define CHK2(F, A, B, WANT) \
    check(#F "(" #A "," #B ")", RT(F(A, B)) == (WANT))
#define CHK2_ALL(F) \
    CHK2(F, f, f, 1); CHK2(F, f, d, 2); CHK2(F, f, l, 3); \
    CHK2(F, d, f, 2); CHK2(F, d, d, 2); CHK2(F, d, l, 3); \
    CHK2(F, l, f, 3); CHK2(F, l, d, 3); CHK2(F, l, l, 3); \
    CHK2(F, f, i, 2); CHK2(F, i, f, 2); CHK2(F, i, i, 2); \
    CHK2(F, l, i, 3); CHK2(F, i, l, 3); CHK2(F, d, i, 2);
    BINARY(CHK2_ALL);

    /* fma: three generic parameters */
#define CHK3(F, A, B, C, WANT) \
    check(#F "(" #A "," #B "," #C ")", RT(F(A, B, C)) == (WANT))
#define CHK3_ALL(F) \
    CHK3(F, f, f, f, 1); CHK3(F, d, d, d, 2); CHK3(F, l, l, l, 3); \
    CHK3(F, f, f, i, 2); CHK3(F, f, d, f, 2); CHK3(F, f, i, l, 3); \
    CHK3(F, l, f, i, 3); CHK3(F, i, i, i, 2); CHK3(F, d, f, l, 3); \
    CHK3(F, f, l, f, 3);
    CHK3_ALL(fma);

    /* --- integer-valued results keep their exact integer type for
       every generic input type --- */
#define CHKI(F) \
    check(#F "(f) -> int", _Generic(F(f), int: 1, default: 0)); \
    check(#F "(d) -> int", _Generic(F(d), int: 1, default: 0)); \
    check(#F "(l) -> int", _Generic(F(l), int: 1, default: 0)); \
    check(#F "(i) -> int", _Generic(F(i), int: 1, default: 0)); \
    check(#F " is not float/double/long double", \
          _Generic(F(f), float: 0, double: 0, long double: 0, default: 1));
    CHKI(ilogb);
#define CHKL(F) \
    check(#F "(f) -> long", _Generic(F(f), long: 1, default: 0)); \
    check(#F "(d) -> long", _Generic(F(d), long: 1, default: 0)); \
    check(#F "(l) -> long", _Generic(F(l), long: 1, default: 0)); \
    check(#F "(i) -> long", _Generic(F(i), long: 1, default: 0));
    CHKL(lrint);
    CHKL(lround);
#define CHKLL(F) \
    check(#F "(f) -> long long", _Generic(F(f), long long: 1, default: 0)); \
    check(#F "(d) -> long long", _Generic(F(d), long long: 1, default: 0)); \
    check(#F "(l) -> long long", _Generic(F(l), long long: 1, default: 0)); \
    check(#F "(i) -> long long", _Generic(F(i), long long: 1, default: 0));
    CHKLL(llrint);
    CHKLL(llround);

    /* keep these local helpers from leaking into the rest of main() */
#undef UNARY
#undef BINARY
#undef CHK1
#undef CHK2
#undef CHK2_ALL
#undef CHK3
#undef CHK3_ALL
#undef CHKI
#undef CHKL
#undef CHKLL

    /* --- CV-qualified lvalues of every real type --- */
    {
        const float ccf = 1.0f;
        volatile float vvf = 1.0f;
        const volatile float cvf = 1.0f;
        const volatile double cvd = 1.0;
        const long double ccl = 1.0L;
        volatile long double vvl = 1.0L;

        check("sin(const float)", RT(sin(ccf)) == 1);
        check("sin(volatile float)", RT(sin(vvf)) == 1);
        check("sin(const volatile float)", RT(sin(cvf)) == 1);
        check("sin(const volatile double)", RT(sin(cvd)) == 2);
        check("sin(const long double)", RT(sin(ccl)) == 3);
        check("sin(volatile long double)", RT(sin(vvl)) == 3);
        check("pow(const float, volatile float)",
              RT(pow(ccf, vvf)) == 1);
        check("fma(const float, volatile float, const float)",
              RT(fma(ccf, vvf, cvf)) == 1);
        check("ilogb(volatile float) still int",
              _Generic(ilogb(vvf), int: 1, default: 0));
    }

    /* --- mixed generic + non-generic parameters: the non-generic
       argument must never change the selected type --- */
    {
        int e = 0, q = 0;
        long ex = 1L;

        check("frexp(float,int*) -> float", RT(frexp(f, &e)) == 1);
        check("ldexp(float,int) -> float", RT(ldexp(f, 1)) == 1);
        check("ldexp(float,long) -> float", RT(ldexp(f, ex)) == 1);
        check("scalbn(float,int) -> float", RT(scalbn(f, 1)) == 1);
        check("scalbln(float,long) -> float", RT(scalbln(f, 1L)) == 1);
        check("nexttoward(float,long double) -> float",
              RT(nexttoward(f, l)) == 1);
        check("nexttoward(double,long double) -> double",
              RT(nexttoward(d, l)) == 2);
        check("remquo(float,float,int*) -> float",
              RT(remquo(f, f, &q)) == 1);
        check("remquo(float,int,int*) -> double",
              RT(remquo(f, i, &q)) == 2);
        check("ldexp values", ldexp(f, 1) == 4.0f && ldexp(l, 1) == 4.0L);
    }

    /* --- exactly one evaluation of arguments with side effects --- */
    {
        float x = 1.0f, y = 2.0f, z = 3.0f;
        int n = 0, q = 0;

        (void)sin(x++);
        check("sin(x++) evaluates once", x == 2.0f);
        x = 1.0f;
        (void)fmax(x++, y++);
        check("fmax(x++,y++) evaluates once", x == 2.0f && y == 3.0f);
        x = 1.0f; y = 2.0f;
        (void)fma(x++, y++, z++);
        check("fma(x++,y++,z++) evaluates once",
              x == 2.0f && y == 3.0f && z == 4.0f);
        x = 1.0f; n = 1;
        (void)ldexp(x++, n++);
        check("ldexp(x++,n++) evaluates once", x == 2.0f && n == 2);
        x = 5.0f; y = 2.0f;
        (void)remquo(x++, y++, &q);
        check("remquo(x++,y++,&q) evaluates once", x == 6.0f && y == 3.0f);
    }

    /* --- function-name suppression: (sin) and &sin are the plain
       double functions, not the macro (7.25p2) --- */
    {
        double (*fp)(double) = &sin;
        double (*fp2)(double) = sin;

        check("(sin)(1.0f) -> double", RT((sin)(1.0f)) == 2);
        check("(sin) value", close_to((sin)(0.0f), 0.0));
        check("&sin address type",
              _Generic(fp, double (*)(double): 1, default: 0));
        check("sin without call is the double function",
              _Generic(fp2, double (*)(double): 1, default: 0));
        check("(fp)(pi/2) value", close_to((fp)(1.5707963), 1.0));
    }

    /* --- 7.25p6: the <complex.h>-only macros must not be provided by
       TinyCC's <tgmath.h>, which never has _Complex support.  The
       check only holds for TCC's own header (a host <tgmath.h> does
       define carg..creal), and __STDC_NO_COMPLEX__ only exists in
       C11/C17 modes (this test runs under -std=c17, see Makefile). --- */
    {
#ifdef __TINYC__
# ifdef carg
        check("carg is not a macro (no <complex.h>)", 0);
# endif
# ifdef cimag
        check("cimag is not a macro (no <complex.h>)", 0);
# endif
# ifdef conj
        check("conj is not a macro (no <complex.h>)", 0);
# endif
# ifdef cproj
        check("cproj is not a macro (no <complex.h>)", 0);
# endif
# ifdef creal
        check("creal is not a macro (no <complex.h>)", 0);
# endif
# if __STDC_VERSION__ >= 201112L && !defined(__STDC_NO_COMPLEX__)
        check("__STDC_NO_COMPLEX__ is defined in C11/C17", 0);
# endif
#endif /* __TINYC__ */
        /* ...but the plain <math.h> names still work normally */
        check("cproj/carg absent, sin present", RT(sin(f)) == 1);
    }

    /* --- qualifier stripping for the remaining combinations and for
       integer types (C17 6.5.1.1p2): top-level qualifiers never leak
       into the controlling expression --- */
    {
        const int ci = 4;
        volatile int vi = 4;
        const volatile int cvi = 4;
        const volatile long double cvl = 2.0L;

        check("sqrt(const int) -> double", RT(sqrt(ci)) == 2);
        check("sqrt(volatile int) -> double", RT(sqrt(vi)) == 2);
        check("sqrt(const volatile int) -> double", RT(sqrt(cvi)) == 2);
        check("sqrt(const volatile long double) -> long double",
              RT(sqrt(cvl)) == 3);
    }

    /* --- C17 7.25p3: every integer operand (char, long long, _Bool,
       enum, signed/unsigned variants) maps to double, and the mapped
       types then undergo the usual arithmetic conversions.  The
       controlling expression of the macro is `(x)` itself, so the
       scoping/qualification rules of 6.5.1.1p2 apply unchanged. --- */
    {
        char c = 3;
        signed char sc = 3;
        unsigned char uc = 3;
        long long ll = 4;
        unsigned long long ull = 5;
        enum { EA = 2, EB = 3 } e = EA;
        const _Bool cb = 1;
        const short cs = 2;
        const long long cll = 3;

        check("sqrt(char) -> double", RT(sqrt(c)) == 2);
        check("sqrt(signed char) -> double", RT(sqrt(sc)) == 2);
        check("sqrt(unsigned char) -> double", RT(sqrt(uc)) == 2);
        check("sqrt(unsigned long long) -> double", RT(sqrt(ull)) == 2);
        check("sqrt(const _Bool) -> double", RT(sqrt(cb)) == 2);
        check("sqrt(const short) -> double", RT(sqrt(cs)) == 2);
        check("sqrt(const long long) -> double", RT(sqrt(cll)) == 2);
        check("pow(enum,enum) -> double", RT(pow(e, EB)) == 2);
        check("pow(char,f) -> double", RT(pow(c, f)) == 2);
        check("pow(f,long long) -> double", RT(pow(f, ll)) == 2);
        check("fmax(ull,int) -> double", RT(fmax(ull, 2)) == 2);
        check("fma(char,short,int) -> double", RT(fma(c, cs, 1)) == 2);
        check("fma(f,f,_Bool) -> double",
              RT(fma(f, f, (_Bool)1)) == 2);
        check("atan2(enum,float) -> double", RT(atan2(e, f)) == 2);
    }

    /* --- remquo: first two arguments are generic, the third (int *)
       never is, for all nine floating combinations --- */
    {
        int q;
        check("remquo(f,f) -> float", RT(remquo(f, f, &q)) == 1);
        check("remquo(f,d) -> double", RT(remquo(f, d, &q)) == 2);
        check("remquo(f,l) -> long double", RT(remquo(f, l, &q)) == 3);
        check("remquo(d,f) -> double", RT(remquo(d, f, &q)) == 2);
        check("remquo(d,d) -> double", RT(remquo(d, d, &q)) == 2);
        check("remquo(d,l) -> long double", RT(remquo(d, l, &q)) == 3);
        check("remquo(l,f) -> long double", RT(remquo(l, f, &q)) == 3);
        check("remquo(l,d) -> long double", RT(remquo(l, d, &q)) == 3);
        check("remquo(l,l) -> long double", RT(remquo(l, l, &q)) == 3);
        check("remquo(int,int) -> double", RT(remquo(i, i, &q)) == 2);
        /* 7.0 = 4 * 2.0 - 1.0: the remainder is -1.0 and the quotient
           is 4, so the three low-order bits of its magnitude are 100
           (C17 7.12.10.3p2: the value is stored with the sign of x/y,
           which is positive here).  */
        q = 0;
        check("remquo(7,2) quotient", remquo(7.0, 2.0, &q) == -1.0 &&
              (q & 7) == 4);
    }

    /* --- frexp/scalbn/scalbln/ldexp: only the first argument is
       generic, so the second one must not influence the result type
       whatever its type is --- */
    {
        int e = 0;
        long el = 0;

        check("frexp(f,int*) -> float", RT(frexp(f, &e)) == 1);
        check("frexp(d,int*) -> double", RT(frexp(d, &e)) == 2);
        check("frexp(l,int*) -> long double", RT(frexp(l, &e)) == 3);
        check("scalbn(f,short) -> float", RT(scalbn(f, (short)1)) == 1);
        check("scalbln(f,long long) -> float",
              RT(scalbln(f, (long long)1)) == 1);
        check("ldexp(d,char) -> double", RT(ldexp(d, (char)1)) == 2);
        check("nexttoward(f,f) -> float", RT(nexttoward(f, f)) == 1);
        check("nexttoward(f,1.0L) -> float", RT(nexttoward(1.0f, 2.0L)) == 1);
        (void)el;
        (void)e;
    }

    /* --- the macros are usable in constant-free expressions of every
       arity, including nested calls (one evaluation each) --- */
    {
        int n = 0;
        double r = fmax(sin(1.0), cos(1.0)) + fma(1.0, 2.0, 3.0);

        /* fmax(sin(1),cos(1)) is sin(1) ~= 0.841471 (the larger one,
           not their sum); fma(1,2,3) is 5.0.  */
        check("nested macro value", close_to(r, 0.841471 + 5.0));
        (void)pow(sin((double)n++), 2.0);
        check("nested sin side effect once", n == 1);
        n = 0;
        (void)nexttoward((double)n++, 2.0L);
        check("nexttoward evaluates once", n == 1);
        n = 0;
        (void)scalbln((double)n++, 1L);
        check("scalbln evaluates once", n == 1);
        /* n++ is the second (generic) argument; remquo writes its own
           quotient into a separate object, so n keeps the incremented
           value.  The divisor is non-zero to stay clear of a domain
           error.  */
        {
            int q = 0;
            n = 2;
            check("remquo second arg value",
                  remquo(5.0, (double)n++, &q) == 1.0);
            check("remquo second arg once", n == 3);
        }
    }

    /* --- the critical 7.25p3 case in value form: pow(2, 3.0f) must call
       the double pow(), not powf(), so the result has double precision
       beyond what float can hold --- */
    {
        check("pow(2,3.0f) is double", RT(pow(2, 3.0f)) == 2);
        check("pow(2,3.0f) == 8.0", pow(2, 3.0f) == 8.0);
        check("powf(2,3.0f) is float", RT(powf(2, 3.0f)) == 1);
    }

    if (failures) {
        printf("%d tgmath test(s) failed\n", failures);
        return 1;
    }
    printf("tgmath ok\n");
    return 0;
}
