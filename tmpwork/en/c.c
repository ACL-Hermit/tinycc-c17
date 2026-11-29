#include <stdio.h>
enum e { X = 1, Y = 2 };
int main(void){
  enum e v = 5;  /* int to enum */
  int i = Y;
  printf("%d %d\n", v, i);
  enum e w = (enum e)3;
  printf("%d\n", w);
  printf("%d %d\n", X < Y, (enum e)1 == X);
  return 0;
}
