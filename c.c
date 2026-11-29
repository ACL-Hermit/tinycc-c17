struct S { union { int a; }; int a; };
int main(void){ struct S s; return 0; }
