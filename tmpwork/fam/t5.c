struct S { int x; int fam[]; };
int main(void){ struct S s = { 1, { 2, 3 } }; return s.fam[0]; }
