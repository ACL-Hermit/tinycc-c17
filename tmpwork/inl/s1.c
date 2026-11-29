inline int f(void) { return 7; }
int (*p)(void) = f;
extern int g(void);
int main(void){ return p == (int(*)(void))g ? 0 : 1; }
