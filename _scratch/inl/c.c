inline int g(void) { return 12; }
void h(void) { extern int g(void); (void)g(); }
