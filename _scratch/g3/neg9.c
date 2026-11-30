int f(void); int g(void);
int main(void){ return _Generic(f, int(*)():1, int(*)(void):2, default:3); }
