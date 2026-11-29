int f(void);
enum { A = 0 ? f() : 4 };
int main(void){ return A; }
