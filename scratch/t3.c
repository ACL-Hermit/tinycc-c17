typedef int F();
typedef int F(int);
int main(void){ F *p = 0; (void)p; return 0; }
