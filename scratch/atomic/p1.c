#include <stdatomic.h>
#include <stdio.h>
#include <stddef.h>

/* _Atomic(T) form */
_Atomic(int) a1 = 5;
_Atomic(int) a2;
/* _Atomic T form */
_Atomic int a3 = 7;
/* _Atomic on pointer target */
int x, y;
_Atomic(int *) ap = &x;
/* typedef of _Atomic(T) */
typedef _Atomic(long) my_long;
/* struct with atomic members */
struct S { _Atomic int v; char c; };
/* sizeof checks */
int main(void) {
    atomic_int ai = 3;
    atomic_char ac = 1;
    my_long ml = 9;
    struct S s = { 11, 'z' };
    int arr[3] = {0};
    _Atomic int arr2[3];
    printf("%d %d %d\n", a1, a3, *ap);
    printf("%d %d %zu %zu %zu %zu\n", atomic_load(&ai), atomic_load(&ac), sizeof(atomic_int), sizeof(atomic_char), sizeof(my_long), sizeof(struct S));
    printf("%d %d\n", atomic_load(&s.v), s.c);
    a2 = 42;
    printf("%d\n", a2);
    atomic_store(&ai, 100);
    printf("%d %d\n", atomic_load(&ai), atomic_exchange(&ai, 55));
    printf("%d\n", atomic_fetch_add(&ai, 7));
    printf("%d\n", ai);
    atomic_init(&arr2[1], 3);
    printf("%d %d\n", atomic_load(&arr2[1]), arr[0]);
    printf("%zu\n", sizeof(_Atomic int));
    return 0;
}
