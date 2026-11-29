#include <stdio.h>
#include <stdint.h>

struct B { _Bool b : 1; };
struct U { unsigned int u : 3; };
struct S { signed int s : 3; };
struct L { unsigned long long l : 10; };
struct U32 { unsigned int u : 32; };
struct I32 { int i : 32; };
struct U64 { unsigned long long u : 64; };

struct B sb = { 2 };
struct U su = { 15 };

int main(void)
{
    struct B lb = { 2 };
    struct B x; x.b = 0;
    printf("static _Bool b=2 -> %d\n", (int)sb.b);
    printf("local  _Bool b=2 -> %d\n", (int)lb.b);
    x.b = 2;
    printf("store  _Bool b=2 -> %d\n", (int)x.b);
    x.b = 1; x.b += 1;
    printf("b+=1 -> %d\n", (int)x.b);
    printf("static u3=15 -> %u\n", (unsigned)su.u);
    printf("_Generic(u3): %s\n",
        _Generic(((struct U){0}).u, unsigned int: "uint", int: "int", default: "other"));
    printf("_Generic(+u3): %s\n",
        _Generic(+((struct U){0}).u, unsigned int: "uint", int: "int", default: "other"));
    printf("_Generic(_Bool:1): %s\n",
        _Generic(((struct B){0}).b, _Bool: "_Bool", unsigned int: "uint", int: "int", default: "other"));
    printf("_Generic(+_Bool:1): %s\n",
        _Generic(+((struct B){0}).b, _Bool: "_Bool", unsigned int: "uint", int: "int", default: "other"));
    printf("_Generic(+signed:3): %s\n",
        _Generic(+((struct S){0}).s, unsigned int: "uint", int: "int", default: "other"));
    printf("_Generic(+u:32): %s\n",
        _Generic(+((struct U32){0}).u, unsigned int: "uint", int: "int", default: "other"));
    printf("_Generic(+i:32): %s\n",
        _Generic(+((struct I32){0}).i, unsigned int: "uint", int: "int", default: "other"));
    printf("_Generic(+ll:10): %s\n",
        _Generic(+((struct L){0}).l, unsigned long long: "ull", int: "int", unsigned int: "uint", default: "other"));
    printf("_Generic(+ull:64): %s\n",
        _Generic(+((struct U64){0}).u, unsigned long long: "ull", int: "int", default: "other"));
    printf("sizeof(typeof(+u3))=%d\n", (int)sizeof(+((struct U){0}).u));
    printf("u3=7; -u3 = %d (should be -7)\n", (int)-(((struct U){7}).u));
    printf("u3 7 > -1: %d (should be 0? no: int -1, 7>-1=1)\n", ((struct U){7}).u > -1);
    printf("u32 4294967295 > 0 %d\n", ((struct U32){4294967295u}).u > 0);
    return 0;
}
