#include <stdio.h>
static int calls;
static int n(int v){ calls++; return v; }
int main(){
  int a = 5; size_t s;
  calls = 0; s = sizeof(char[n(a)]); printf("A %zu %d\n", s, calls);
  calls = 0; s = sizeof(int[a][a+1]); printf("B %zu %d\n", s, calls);
  int (*p)[n(3)];
  calls = 0; s = sizeof(*p); printf("C %zu %d\n", s, calls);
  calls = 0; s = sizeof p; printf("D %zu %d\n", s, calls);
  printf("E %zu\n", sizeof(a));
  int v[n(a)];
  calls = 0; s = sizeof v; printf("F %zu %d\n", s, calls);
  return 0;
}
