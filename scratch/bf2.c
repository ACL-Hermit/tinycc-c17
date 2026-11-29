#include <stdio.h>
#include <string.h>

struct B1 { _Bool a:1; _Bool b:1; _Bool c:1; _Bool d:1; };
struct B2 { _Bool a:1; int b:31; };
struct Z1 { unsigned a:3; unsigned :0; unsigned b:3; };
struct Z2 { unsigned a:3; int :0; unsigned b:3; };
struct P1 { unsigned a:1; unsigned b:32; };
struct L1 { long long a:1; unsigned long long b:40; };
struct C1 { char a:3; short b:7; };

#define SHOW(T) printf(#T " size=%d align=%d\n", (int)sizeof(struct T), (int)_Alignof(struct T))

static void dump(void *p, unsigned n) {
    unsigned i;
    for (i = 0; i < n; i++) printf("%02X", ((unsigned char *)p)[i]);
    printf("\n");
}

int main(void)
{
    SHOW(B1); SHOW(B2); SHOW(Z1); SHOW(Z2); SHOW(P1); SHOW(L1); SHOW(C1);

    {
        struct B1 s;
        memset(&s, 0, sizeof s);
        s.a = 0; s.b = 1; s.c = 0; s.d = 1;
        dump(&s, sizeof s);
        printf("B1 vals %d %d %d %d\n", s.a, s.b, s.c, s.d);
        s.b = 2; s.c = -1; s.d = 0; s.a = 3;
        printf("B1 trunc %d %d %d %d\n", s.a, s.b, s.c, s.d);
        printf("B1 prom sizeof=%d\n", (int)sizeof(s.a + 0));
    }
    {
        struct Z1 s;
        memset(&s, 0, sizeof s);
        s.a = 5; s.b = 5;
        dump(&s, sizeof s);
        printf("Z1 %u %u\n", s.a, s.b);
        struct Z2 t;
        memset(&t, 0, sizeof t);
        t.a = 5; t.b = 5;
        dump(&t, sizeof t);
        printf("Z2 %u %u\n", t.a, t.b);
    }
    {
        struct P1 s;
        memset(&s, 0, sizeof s);
        s.a = 1; s.b = 0xFFFFFFFF;
        dump(&s, sizeof s);
        printf("P1 %u %u %d\n", s.a, s.b, (int)sizeof(s.b + 0));
    }
    {
        struct L1 s;
        memset(&s, 0, sizeof s);
        s.a = 1; s.b = 0xFFFFFFFFFFULL;
        dump(&s, sizeof s);
        printf("L1 %d %llu sizeof(a+0)=%d sizeof(b+0)=%d\n",
               (int)s.a, (unsigned long long)s.b,
               (int)sizeof(s.a + 0), (int)sizeof(s.b + 0));
    }
    {
        struct C1 s;
        memset(&s, 0, sizeof s);
        s.a = -1; s.b = -1;
        dump(&s, sizeof s);
        printf("C1 %d %d si=%d,%d\n", s.a, s.b, (int)sizeof(s.a + 0), (int)sizeof(s.b + 0));
        /* promotion checks */
        printf("C1 a-2<0 %d  b-64<0 %d\n", s.a - 2 < 0, s.b - 64 < 0);
    }
    /* unsigned bitfield of full width promotes to unsigned int */
    {
        struct { unsigned u : 32; } s;
        s.u = 0xFFFFFFFFu;
        printf("full32 %u %d %d\n", s.u, (int)sizeof(s.u + 0), s.u - 1 > 0);
    }
    {
        struct { unsigned u : 31; int i : 31; } s;
        s.u = 0x7FFFFFFF; s.i = 0x40000000;
        printf("w31 %d %d\n", (int)sizeof(s.u + 0), (int)sizeof(s.i + 0));
    }
    /* unsigned short / char bitfields promote to int */
    {
        struct { unsigned char c : 8; unsigned short s : 16; } s;
        s.c = 0xFF; s.s = 0xFFFF;
        printf("uch %d %d\n", s.c - 256 < 0, s.s - 65536 < 0);
        printf("sz %d %d\n", (int)sizeof(s.c + 0), (int)sizeof(s.s + 0));
    }
    return 0;
}
