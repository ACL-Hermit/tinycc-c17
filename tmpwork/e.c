struct S { int n; int fam[]; };
static struct S s = { 1, { 2, 3 } };
int main(void){ return s.n; }
