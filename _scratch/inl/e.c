inline int g(void) { return 12; }
void h(void) { extern int g(void); }
int main(void){ return h(); }
