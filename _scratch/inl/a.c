extern int printf(const char*, ...);
inline int f1(void) { return 1; }
int f1(void);            /* post-declaration: makes it an external definition */
inline int f2(void) { return 2; }
extern int f2(void);
int f3(void);
inline int f3(void) { return 3; }
int main(void){ printf("%d %d %d\n", f1(), f2(), f3()); return 0; }
