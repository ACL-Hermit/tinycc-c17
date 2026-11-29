struct X { int a; int f[]; }; int main(){ struct X x = {1, {2}}; return x.a; }
