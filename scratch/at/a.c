#include <stdatomic.h>
#include <stdio.h>
int main(void) {
    _Atomic(int) a = 1;
    _Atomic int b = 2;
    int _Atomic c = 3;
    _Atomic(int[4]) arr;   /* should be error */
    _Atomic(void(void)) fn; /* should be error */
    _Atomic(const int) ci;  /* should be error */
    _Atomic(_Atomic(int)) d; /* should be error */
    (void)a;(void)b;(void)c;(void)arr;(void)fn;(void)ci;(void)d;
    return 0;
}
