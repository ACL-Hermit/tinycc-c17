struct S { int x; int fam[]; };
int main(void){ static struct S s = { 1, { 2, 3 } }; return s.fam[1]; }
