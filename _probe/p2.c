#include <stddef.h>
#include <stdio.h>
struct T { _Static_assert(1, "only"); };
struct N { _Static_assert(1, "a"); _Static_assert(2>1, "b"); };
struct P { char c; _Static_assert(sizeof(char)==1, "c"); int d; };
struct Q { int a; _Static_assert(offsetof(struct Q, a) == 0, "off"); };
int main(void){
  printf("%zu %zu %zu %zu\n", sizeof(struct T), _Alignof(struct T), sizeof(struct N), sizeof(struct P));
  return 0;
}
