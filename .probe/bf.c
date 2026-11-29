#include <stdio.h>
#include <string.h>

struct B1 { _Bool b : 1; };
struct B3 { _Bool b : 3; };
struct B7 { _Bool b : 7; unsigned v : 25; };
struct B8 { _Bool b : 8; };
struct Z1 { unsigned a : 3; int : 0; unsigned b : 3; };
struct Z2 { int : 0; unsigned b : 3; };
struct Z3 { unsigned a : 3; int : 0; };
struct Z4 { char a; long long : 0; char b; };
struct Z5 { char a; unsigned : 0; char b; };
struct Z6 { unsigned a:1; unsigned :0; unsigned :0; unsigned b:1; };

#define P(T, expr) printf(#T " " #expr " = %d\n", (int)(expr))
int main(void)
{
    struct B1 b1; struct B3 b3; struct B7 b7; struct B8 b8;
    struct Z1 z1; struct Z2 z2; struct Z3 z3; struct Z4 z4;
    struct Z5 z5; struct Z6 z6;

    printf("sizes: B1=%d B3=%d B7=%d B8=%d\n",
           (int)sizeof(struct B1), (int)sizeof(struct B3),
           (int)sizeof(struct B7), (int)sizeof(struct B8));
    printf("sizes: Z1=%d Z2=%d Z3=%d Z4=%d Z5=%d Z6=%d\n",
           (int)sizeof(struct Z1), (int)sizeof(struct Z2), (int)sizeof(struct Z3),
           (int)sizeof(struct Z4), (int)sizeof(struct Z5), (int)sizeof(struct Z6));
    printf("aligns: Z1=%d\n", (int)__alignof__(struct Z1));

    memset(&b1, 0, sizeof b1); b1.b = 5; P(b1, b1.b);
    memset(&b1, 1, sizeof b1); P(b1, b1.b);
    memset(&b3, 0, sizeof b3); b3.b = 5; P(b3, b3.b);
    memset(&b3, 0xff, sizeof b3); P(b3, b3.b);
    memset(&b7, 0, sizeof b7); b7.b = 2; b7.v = 0x1ffffff; P(b7, b7.b + b7.v);
    memset(&b8, 0, sizeof b8); b8.b = 300; P(b8, b8.b);

    /* promotions */
    memset(&b1, 0, sizeof b1);
    printf("promo: sizeof(b1.b)=%d sizeof(+b1.b)=%d sizeof(b1.b+0)=%d\n",
           (int)sizeof(b1.b), (int)sizeof(+b1.b), (int)sizeof(b1.b + 0));
    printf("promo: -b1.b-1 = %d, ~b1.b = %d\n", -b1.b - 1, ~b1.b);
    { struct B3 t; memset(&t, 0, sizeof t); t.b = 1;
      printf("promo3: ~t.b = %d, t.b-b3.b = %d\n", ~t.b, t.b - 1); }
    { struct Z1 u; memset(&u, 0, sizeof u); u.a = 5; u.b = 6;
      printf("z1: %d %d\n", u.a, u.b); }
    { struct Z4 u; memset(&u, 0xff, sizeof u); u.a = 1; u.b = 2;
      printf("z4: %d %d bytes %02x %02x %02x %02x\n", u.a, u.b,
        ((unsigned char*)&u)[0], ((unsigned char*)&u)[1],
        ((unsigned char*)&u)[2], ((unsigned char*)&u)[3]); }
    { struct Z6 u; memset(&u, 0, sizeof u); u.a = 1; u.b = 1;
      printf("z6: %d %d\n", u.a, u.b); }
    return 0;
}
