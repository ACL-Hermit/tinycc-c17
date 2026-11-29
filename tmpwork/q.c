void f(int a[restrict 10]);
void f(int *restrict a) { _Static_assert(_Generic(&a, int *restrict *: 1, default: 0), "restr"); }
void g(int a[restrict]) { (void)a; }
int main(void){return 0;}
