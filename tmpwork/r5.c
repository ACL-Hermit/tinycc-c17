void f(int a[restrict]);
void g(int a[restrict 10]);
void h(int a[static restrict 10]);
void i2(int a[restrict static 10]);
void j(int a[const volatile restrict *]);
