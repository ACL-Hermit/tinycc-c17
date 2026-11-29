struct S { int n; char fam[]; };
int main(void){ struct S s = { 1, { 2, 3 } }; return s.n; }
