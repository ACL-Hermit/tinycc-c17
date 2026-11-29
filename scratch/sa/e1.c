struct S { _Static_assert(1, "only"); };
int main(void){ struct S s; (void)s; return 0; }
