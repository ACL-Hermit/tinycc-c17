#include <stdio.h>
int main(void){
  _Generic(__func__, char*: puts("char*"), const char*: puts("const char*"), default: puts("other"));
  _Generic(&__func__, const char (*)[5]: puts("const char(*)[5]"), char (*)[5]: puts("char(*)[5]"), default: puts("other2"));
  printf("%d\n", (int)sizeof(__func__));
  return 0;
}
