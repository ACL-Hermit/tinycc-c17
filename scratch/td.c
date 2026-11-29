typedef int T; typedef int T;
typedef unsigned long UL; typedef unsigned long UL;
typedef int I1; typedef I1 I2; typedef int I2; typedef I1 I2;
typedef const int CI; typedef const CI CI; typedef const int CI;
typedef int A3[3]; typedef int A3[3];
typedef int AA[2][3]; typedef int AA[2][3];
typedef int *P; typedef int *P;
typedef int fn(int, double); typedef int fn(int x, double y);
typedef struct S S; struct S { int a; }; typedef struct S S;
typedef int (*FP)(int); typedef int (*FP)(int);
static int use(void) {
    typedef double D; { typedef double D; D x = 1.5; return (int)x; }
    return 0;
}
int main(void) {
    typedef char C; typedef char C;
    typedef int L; { typedef double L; L y = 2.5; if (y < 2) return 1; }
    { int T = 42; if (T != 42) return 1; }
    return use();
}
