#include <stdio.h>
int main(void){
  printf("gcc-like generic: %d\n", _Generic(__func__, char*:1, const char*:2, default:3));
  return 0;
}
