int f(unsigned char c){ switch(c){ case 0: return 1; case 256: return 2; } return 3; }
int g(unsigned int u){ switch(u){ case -1: return 1; case 4294967295u: return 2; } return 3; }
int h(int x){ switch(x){ case 5 ... 1: return 1; default: return 2; } }
int main(void){ return f(0)+f(1)+g(0); }
