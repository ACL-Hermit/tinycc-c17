#include <stdio.h>
int main(void){
  printf("sizeof=%d gen=%d\n", (int)sizeof(__func__),
    _Generic(__func__, char*:1, const char*:2, default:3));
  return 0;
}
