int f(unsigned x){ int r=0; switch(x){ case -1: r=1; break; case 0xffffffffu: r=2; break;} return r;}
int main(){ return f(0xffffffffu)-2; }
