#include <stdbool.h>
#include <stdio.h>
#if !defined(bool) || !defined(true) || !defined(false) || !defined(__bool_true_false_are_defined)
#error missing
#endif
#if true
int pt = 1;
#else
int pt = 0;
#endif
#if !false
int pf = 1;
#else
int pf = 0;
#endif
#if __bool_true_false_are_defined == 1
int pd = 1;
#else
int pd = 0;
#endif
_Static_assert(_Generic((bool)0, _Bool: 1, default: 0), "bool type");
_Static_assert(_Generic(true, int: 1, default: 0), "true int");
_Static_assert(_Generic(false, int: 1, default: 0), "false int");
#include <stdbool.h>
int x;
_Static_assert((bool)2 == 1, "c1");

int main(void){ printf("%d %d %d %d %d %d %d %d\n", pt, pf, pd, (int)(bool)2, (int)(bool)0.5, (int)(bool)0.0, (int)(bool)(void*)&x, (int)(bool)NULL); return 0; }
