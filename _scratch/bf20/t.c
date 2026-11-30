#include <stdio.h>
#include <string.h>
struct B { _Bool a:1; _Bool b:1; unsigned c:2; _Bool d:1; };
struct Z { unsigned a:3; unsigned :0; unsigned b:3; };
struct Z2 { unsigned char a:2; unsigned :0; unsigned char b:2; };
struct B2 { _Bool a:1; _Bool :0; _Bool b:1; };
union U { _Bool f:1; unsigned x:4; };
static void dump(const void *p, int n){int i;for(i=0;i<n;i++)printf("%02X",((const unsigned char*)p)[i]);}
int main(void){
  struct B b; memset(&b,0,sizeof b);
  b.a=1;b.b=1;b.c=3;b.d=1;
  printf("sizeof B=%zu ", sizeof b); dump(&b,sizeof b); printf("\n");
  b.a=1;b.b=1;b.c=0;b.d=0;
  printf("vals %d %d %u %d\n", (int)b.a,(int)b.b,(unsigned)b.c,(int)b.d);
  b.a=2;b.c=5;   /* _Bool truncation to 1 bit, c masked */
  printf("trunc %d %u\n", (int)b.a,(unsigned)b.c);
  struct Z z; memset(&z,0,sizeof z);
  printf("sizeof Z=%zu\n", sizeof z);
  z.a=5; z.b=6; printf("Z %u %u ", (unsigned)z.a,(unsigned)z.b); dump(&z,sizeof z); printf("\n");
  printf("sizeof(struct Z2)=%zu\n", sizeof Z2);
  struct B2 b2; memset(&b2,0,sizeof b2); b2.a=1;b2.b=1;
  printf("B2 %zu %d %d\n", sizeof b2, (int)b2.a,(int)b2.b);
  /* promotions */
  printf("promo_bool_bf=%zu\n", sizeof(b.a+0));
  printf("promo_u3=%zu\n", sizeof(z.a+0));
  printf("promo_c2=%zu\n", sizeof(b.c+0));
  printf("signed_neg=%d\n", (int)(((struct {signed s:2;}){{-1}}).s));
  printf("neg_cmp=%d\n", ((struct {signed s:2;}){{-1}}).s < 0);
  /* _Bool bitfield assignment from any scalar: nonzero -> 1 */
  b.a = 42; printf("b42=%d\n", (int)b.a);
  b.a = 0;  printf("b0=%d\n", (int)b.a);
  union U u; memset(&u,0,sizeof u); u.f=1; printf("unionU %zu %d\n", sizeof u,(int)u.f);
  u.x=0; u.f=7; printf("u.f after 7=%d\n",(int)u.f);
  /* three _Bool bitfields packed into one byte */
  struct { _Bool x:1,y:1,z:1; } p3; memset(&p3,0,sizeof p3); p3.x=p3.y=p3.z=1;
  printf("p3 size=%zu %d%d%d\n", sizeof p3, (int)p3.x,(int)p3.y,(int)p3.z);
  return 0;
}
