_Static_assert(1, "file scope");
struct S { int a; _Static_assert(sizeof(int)==4, "in struct"); };
union U { _Static_assert(1, "only assert in union"); };
struct T { _Static_assert(1, "only assert in struct"); };
int main(void){
  _Static_assert(1, "block");
  int x = 1; (void)x;
  _Static_assert(1, "after stmt");
  for (_Static_assert(1, "for"); ; ) break;
  for (_Static_assert(1, "for2"); 0; ) {}
  return sizeof(struct T) + sizeof(union U);
}
