typedef int *ip;
struct S;
void f1(int * restrict);
void f2(int [restrict]);
void f3(int a[restrict]);
void f4(int a[static restrict 8]);
void f5(int [restrict static 4]);
void f6(int a[const volatile restrict]);
void f7(int m[restrict 4][4]);
void f8(int a[restrict 8]);
void mat2(int a[4][restrict 4]);
void (*ap[restrict 4])(void);
void f9(int (*a[restrict])(void));
int * restrict * restrict pp(int * restrict * restrict q);
restrict ip a1;
ip restrict a2;
void fA(int a[restrict]);
void fA(int *a) {}
int main(void){return 0;}
