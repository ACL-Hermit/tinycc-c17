int f(void) { return ({ 1; }); }
int g(int x) { return x ?: 2; }
int a[] = {};
int z[0];
struct empty {};
_Static_assert(1);
int h(void *p) { return *(int*)p + (p+1==p); }
int main(void){ return 0; }
