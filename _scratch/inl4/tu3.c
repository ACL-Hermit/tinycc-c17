extern int printf(const char*,...);
int (*fp1(void))(int,int);
int (*fp2(void))(int,int);
int add(int,int);
int main(void){ printf("eq=%d %d\n", fp1()==fp2(), add(1,1)); return 0; }
