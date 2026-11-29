#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
int main(void){ printf("%zu %zu %zu\n", sizeof(max_align_t), _Alignof(max_align_t), sizeof(size_t)); return 0; }
