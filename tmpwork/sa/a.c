_Static_assert(1, "file1");
int x;
_Static_assert(sizeof(x)==4, "file2");
struct S { _Static_assert(1, "s1"); int a; _Static_assert(1,"s2"); int b:3; _Static_assert(1,"s3"); union { int c; char d; }; _Static_assert(1,"s4"); };
int main(void) {
  _Static_assert(1, "b1");
  int y = 3;
  _Static_assert(sizeof y == 4, "b2");
  { _Static_assert(1, "nested"); }
  return x + (int)sizeof(struct S) - 4;
}
