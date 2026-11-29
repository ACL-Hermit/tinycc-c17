#include <stdbool.h>
#undef bool
#undef true
#undef false
#undef __bool_true_false_are_defined
#define bool int
#define true 42
#define false 7
#include <stdio.h>
int main(void){ bool b = true; printf("%d %d %d\n", 0, b, false); return 0; }
