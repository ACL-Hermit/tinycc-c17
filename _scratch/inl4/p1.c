extern inline int f(void) { static int s = 0; s++; return s; }
int main(void){ return f(); }
