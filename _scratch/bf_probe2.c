#include <stdio.h>
struct Z { unsigned a:3; unsigned :0; unsigned b:3; };
struct Z2 { unsigned :0; unsigned b:3; };
struct Z3 { char c; int :0; int b:3; };
struct L { unsigned long long l:10; };
struct U3 { unsigned u:3; };
struct S3 { signed s:3; };
struct B { _Bool b:1; };
extern int ext;
struct B gb;
void test(void) { struct B l = { ext }; printf("local init from var 2: %d\n", (int)l.b); gb.b = ext; printf("store from var: %d\n", (int)gb.b); }
int main(void)
{
  printf("sizeof Z=%d Z2=%d Z3=%d\n", (int)sizeof(struct Z), (int)sizeof(struct Z2), (int)sizeof(struct Z3));
  printf("Z a=%d b=%d\n", (int)((char*)&(struct Z){0})[0], (int)((char*)&(struct Z){0})[4]);
  { struct U3 x = {0}; printf("(u3-1)>0: %d (want 0)\n", (x.u - 1) > 0); }
  { struct S3 x = {0}; printf("(s3-1)<0: %d (want 1)\n", (x.s - 1) < 0); }
  { struct L x = {0}; printf("(l-1)>0: %d (want 0)\n", (x.l - 1) > 0); }
  { struct U3 x = {5}; printf("u3*3=%d (want 15)\n", x.u * 3); }
  { struct U3 x; x.u = 9; printf("store u3=9 -> %d (want 1)\n", (int)x.u); }
  { struct U3 x; x.u = -1; printf("store u3=-1 -> %d (want 7)\n", (int)x.u); }
  { struct B x = {255}; printf("bool init 255 -> %d\n", (int)x.b); }
  { static struct B sb2 = { 256 }; printf("static bool 256 -> %d\n", (int)sb2.b); }
  { struct B x; x.b = 0; x.b--; printf("b-- -> %d (want 1)\n", (int)x.b); }
  { struct B x; x.b = 0; x.b = !x.b; printf("!b -> %d\n", (int)x.b); }
  { struct B x; x.b = 0; printf("b++ -> %d val %d (want 0,1)\n", x.b++, (int)x.b); }
  { struct B x; x.b = 1; x.b += 2; printf("b+=2 -> %d (want 1)\n", (int)x.b); }
  return 0;
}
int ext = 2;
