#include <stdio.h>
int variable_check(void) {
    _Alignas(64) int l1;
    _Alignas(16) char c;
    l1 = 1; c = 2;
    printf("l1 addr%%64=%d  c addr%%16=%d\n", (int)((unsigned long)&l1 % 64), (int)((unsigned long)&c % 16));
    return l1 + c;
}
static _Alignas(64) char sbuf[3];
_Alignas(32) static int s2;
int main(void){
    variable_check();
    printf("sbuf%%64=%d s2%%32=%d\n", (int)((unsigned long)sbuf%64), (int)((unsigned long)&s2%32));
    return 0;
}
