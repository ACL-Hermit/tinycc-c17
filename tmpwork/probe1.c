#include <stdio.h>

struct S { int b:3; };

int fn(int x) { return x; }
int arr[3];
int arr2[2][5];

#define P(expr, ...) _Generic(expr, __VA_ARGS__)

int main(void)
{
    const int ci = 1;
    volatile int vi = 2;
    const volatile int cvi = 3;
    int * const pci = 0;
    struct S s = {1};
    const int carr[3] = {0};

    printf("ci int: %d\n", P(ci, int:1, default:0));
    printf("vi int: %d\n", P(vi, int:1, default:0));
    printf("cvi int: %d\n", P(cvi, int:1, default:0));
    printf("pci int*: %d\n", P(pci, int*:1, default:0));
    printf("bitfield int: %d\n", P(s.b, int:1, default:0));
    printf("fn func-ptr: %d\n", P(fn, int(*)(int):1, default:0));
    printf("arr decay: %d\n", P(arr, int*:1, default:0));
    printf("arr2 decay: %d\n", P(arr2, int(*)[5]:1, default:0));
    printf("carr decay: %d\n", P(carr, const int*:1, default:0));
    printf("deref array: %d\n", P(*arr2, int*:1, default:0));
    return 0;
}
