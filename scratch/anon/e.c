struct S { int a; union { int b; struct { int c; int d; }; }; };
struct S s;
int main(void){ struct S *p=&s; p->c=1; return p->c; }
