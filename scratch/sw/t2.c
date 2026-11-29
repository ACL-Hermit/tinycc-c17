int f(long long x){ switch(x){ case 0x100000001LL: return 1; case 1: return 2; } return 0; }
int main(){ return f(0x100000001LL)-1; }
