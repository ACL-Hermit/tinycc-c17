struct S { int a; _Static_assert(sizeof(int)==4, "int"); char b; };
union U { int a; _Static_assert(sizeof(int)==4, "u"); };
struct O { struct { _Static_assert(1, "anon"); int x; } in; union { _Static_assert(1,"u2"); char c; }; };
typedef struct { _Static_assert(1,"td"); int a[3]; } TS;
int main(void){
  _Static_assert(1, "block");
  { _Static_assert(2, "nested"); }
  int x = 0; (void)x;
  { _Static_assert(sizeof(TS)==12, "ts"); }
  return 0;
}
