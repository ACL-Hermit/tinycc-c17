struct B { _Alignas(8) int x : 3; };
int main(void){ struct B b; b.x = 1; return b.x; }
