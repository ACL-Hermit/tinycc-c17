#include <stdio.h>
_Thread_local int g = 7;
extern _Thread_local int e;
_Thread_local int e = 3;
static _Thread_local int sg[2] = {1,2};
_Thread_local struct { int a; } st = { 5 };
_Thread_local int (*fp)(void);
static int f(void){ return 11; }
void bump(void) { static _Thread_local int c; extern _Thread_local int g; c++; g++; printf("c=%d\n", c); }
int main(void) {
  fp = f;
  bump(); bump();
  printf("g=%d e=%d sg=%d st=%d fp=%d\n", g, e, sg[1], st.a, fp());
  return 0;
}
