extern inline int f(void);
int f(void) { return 42; }
int g(void) { return (int)(long)&f; }
