struct X { int a; int f[]; }; int main(){ struct X x = {3}; return x.a!=3; }
