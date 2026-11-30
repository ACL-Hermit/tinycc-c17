#include <stdio.h>
#define CAT(a, ...) a ## __VA_ARGS__
#define XCAT(a, ...) CAT(a, __VA_ARGS__)
#define STR(x) #x
#define XSTR(...) STR(__VA_ARGS__)
#define OUTER(...) INNER(__VA_ARGS__)
#define INNER(...) printf(__VA_ARGS__)
#define P1(a, ...) a ## __VA_ARGS__
#define P2(...) __VA_ARGS__ ## z
#define P3(...) q ## __VA_ARGS__
#define P4(...) l ## __VA_ARGS__ ## m
#define G(fmt, ...) f(fmt, ##__VA_ARGS__)
#define V(...) __VA_ARGS__
int f(const char *a, ...) { return a != 0; }
int main(void){
  int foobar = 1, baz = 2, _z = 3, q_ = 4, l = 5, m = 6;
  printf("%d\n", CAT(foo, bar));
  printf("%d\n", XCAT(foo, bar));
  printf("[%s]\n", XSTR(1, 2, 3));
  printf("[%s]\n", XSTR());
  printf("[%s]\n", XSTR( a ,  b ));
  OUTER("%d %d\n", 1, 2);
  { int x = P2(); (void)x; }
  printf("[%s]\n", XSTR(V()));
  return 0;
}
