#include <stdio.h>
#include <wchar.h>
int main(void){
  printf("u  %d\n", (int)sizeof(u"\U0001F600"));
  printf("U  %d\n", (int)sizeof(U"\U0001F600"));
  printf("u8 %d\n", (int)sizeof(u8"\U0001F600"));
  printf("L  %d\n", (int)sizeof(L"\U0001F600"));
  return 0;
}
