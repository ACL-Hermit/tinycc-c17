struct S { int x; int fam[]; };
int main(void){ struct S s; return sizeof(s.fam); }
