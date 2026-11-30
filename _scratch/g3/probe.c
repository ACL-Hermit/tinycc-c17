#include <stdio.h>
#include <stdatomic.h>

int gi = 7;
const int ci = 1;
volatile int vi = 2;
_Atomic int ai = 3;
int * const cp = &gi;
const int * const ccp = &ci;
int arr[3];
const int carr[3] = {1,2,3};
char s5[5];
const char cs5[5] = "abcd";
int a23[2][3];
const int ca23[2][3];
void fn(int);
struct S { int i; unsigned u:3; int bf:3; } st = {1,2,-1};

#define P(name, expr, ...) printf(name " = %d\n", _Generic((expr), __VA_ARGS__))

int main(void)
{
  P("ci int", ci, int:1, default:0);
  P("ci const int", ci, const int:9, int:1, default:0);
  P("vi int", vi, int:1, volatile int:9, default:0);
  P("ai int", ai, int:1, _Atomic int:9, default:0);
  P("cp int*", cp, int *:1, int * const:9, default:0);
  P("cast const int", (const int)1, int:1, const int:9, default:0);
  P("cast int* const", (int * const)0, int *:1, int * const:9, default:0);
  P("arr int*", arr, int *:1, default:0);
  P("carr const int*", carr, const int *:1, default:0);
  P("s5 char*", s5, char *:1, default:0);
  P("cs5 const char*", cs5, const char *:1, default:0);
  P("lit char*", "lit", char *:1, const char *:9, default:0);
  P("a23 int(*)[3]", a23, int (*)[3]:1, int **:9, default:0);
  P("ca23 const int(*)[3]", ca23, const int (*)[3]:1, default:0);
  P("fn", fn, void (*)(int):1, default:0);
  P("fn compat", fn, void (*)():1, default:0);
  P("default first", 1L, default:5, int:1);
  P("default last", 1L, int:1, default:5);
  P("default mid", 1L, int:1, default:5, long:2);
  P("bf unsigned", st.u, unsigned int:1, int:9, default:0);
  P("bf int", st.bf, int:1, unsigned int:9, default:0);
  P("bf +u", +st.u, int:1, unsigned int:9, default:0);
  /* lvalue preservation */
  int x = 0;
  _Generic(x, int: x) = 42;
  printf("lvalue = %d\n", x);
  /* unevaluated */
  int i = 0;
  int r = _Generic(i++, int: 1, default: 0);
  printf("i after controlling = %d r=%d\n", i, r);
  r = _Generic(i, int: sizeof(i++), default: 0);
  printf("i after sizeof selected = %d r=%d\n", i, r);
  r = _Generic(1, int: 1, long: ++i, default: 0);
  printf("i after unselected ++ = %d r=%d\n", i, r);
  return 0;
}
