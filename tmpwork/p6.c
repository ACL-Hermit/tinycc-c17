void _Noreturn f(void);
static inline _Noreturn int g(void){ return 1; }
_Noreturn _Noreturn void h(void);
int main(void){ return g()-1; }
