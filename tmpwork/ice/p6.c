int f(void);
enum { A = 1 || f() };
int main(void){ return A; }
