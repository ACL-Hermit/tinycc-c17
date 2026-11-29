#include <stdio.h>
#include <assert.h>
_Static_assert(1, "file");
static_assert(1, "file-macro");
struct S { int a; _Static_assert(1, "mid"); int b; };
union U { _Static_assert(1, "u"); int a; };
struct T { _Static_assert(1, "only"); };
struct A { _Static_assert(sizeof(struct A) >= 0, "self"); int x; };
int main(void) {
  int x = 1;
  _Static_assert(1, "before");
  x++;
  _Static_assert(1, "after-stmt");
  { _Static_assert(1, "nested"); x++; _Static_assert(1, "nested2"); }
  if (x) { x--; _Static_assert(1, "in if"); }
  for (_Static_assert(1, "for"); x < 3; x++) { x++; }
  for (x = 0; x < 1; x++) { _Static_assert(1, "body"); }
  x += sizeof(struct { _Static_assert(1, "anon"); int q; });
  printf("%d\n", x);
  return 0;
}
