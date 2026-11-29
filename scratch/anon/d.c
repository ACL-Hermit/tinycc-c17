struct T { struct { int a; } x, y; };
struct T t;
int main(void){ t.x.a=1; t.y.a=2; return t.x.a+t.y.a; }
