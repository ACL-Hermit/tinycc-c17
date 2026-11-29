#include <stdio.h>
int main(void){
  unsigned char c = 200;
  switch (c) { case 256: puts("256"); break; case 0: puts("0"); break; case 200: puts("200"); break; default: puts("def"); }
  unsigned char d = 255;
  switch (d) { case -1: puts("d -1"); break; case 255: puts("d 255"); break; default: puts("ddef"); }
  return 0;
}
