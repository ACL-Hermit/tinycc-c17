struct S { int n; int a[]; };
int f(struct S *s){ return sizeof(s->a); }
