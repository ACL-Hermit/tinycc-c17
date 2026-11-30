static int gv;
inline int f(void) { return gv; }
int gv2;
int main(void){ return f(); }
