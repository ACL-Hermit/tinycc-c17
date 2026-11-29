#include <stddef.h>
#include <stdio.h>
int main(void) {
    printf("%zu %zu %zu %zu\n", sizeof(max_align_t), _Alignof(max_align_t),
           _Alignof(long double), _Alignof(long long));
    return 0;
}
