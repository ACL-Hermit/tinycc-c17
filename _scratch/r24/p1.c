#include <stdio.h>
int main(void){
  switch ((int)0) { case 0x100000000LL: puts("a"); break; case 0: puts("zero"); break; }
  return 0;
}
