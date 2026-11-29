#include <stdio.h>
enum { K = 5 };
static int arr[K * 2 + (K > 3 ? 1 : 100)];
int main(void){
  printf("%zu\n", sizeof arr / sizeof arr[0]);
  return 0;
}
