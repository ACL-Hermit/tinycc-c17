struct S { int x; int fam[]; };
union U { struct S s; int i; };
int main(void){ return 0; }
