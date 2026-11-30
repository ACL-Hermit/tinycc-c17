#include <stdio.h>
#include <string.h>
int main(void){
 int \u00E9 = 1;
 printf("start-ident %d\n", \u00E9);
 char s[] = "a\U0001F600b";
 printf("u8len %d %02X %02X %02X %02X\n", (int)sizeof s, (unsigned char)s[1],(unsigned char)s[2],(unsigned char)s[3],(unsigned char)s[4]);
 printf("bmp %d\n", (int)sizeof("\u03B1"));
 return 0;
}
