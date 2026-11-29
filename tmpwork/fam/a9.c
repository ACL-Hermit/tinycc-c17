struct S { int x; int fam[]; };
int main(void){ struct S s = { .fam = {1,2} }; return 0; }
