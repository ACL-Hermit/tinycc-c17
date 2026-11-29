extern inline int f(void);
int f(void) { return 7; }
int g(void){ return (int)(long)&f; }
