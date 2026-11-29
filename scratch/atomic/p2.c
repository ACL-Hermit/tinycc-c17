#include <stdatomic.h>
#include <stdio.h>
int x = 5;
_Atomic(int *) ap = &x;
int *plain = &x;
int main(void){
    printf("ap=%p plain=%p &x=%p\n", (void*)ap, (void*)plain, (void*)&x);
    printf("*ap=%d *plain=%d\n", *ap, *plain);
    _Atomic(int*) bp; bp = &x;
    printf("bp=%p *bp=%d\n", (void*)bp, *bp);
    return 0;
}
