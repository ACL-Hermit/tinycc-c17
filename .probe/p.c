#include <stdalign.h>
#include <stddef.h>
struct B { _Alignas(4) int x : 2; };
struct S { char c; _Alignas(8) int x; };
int f(_Alignas(8) int x){return x;}
register _Alignas(8) int rv;
typedef int _Alignas(8) T8;
_Alignas(4) int fn(void);
_Alignas(1) int weak;
_Alignas(3) int bad;
_Alignas(-4) int neg;
_Alignas(64) int g64;
_Alignas(0) int zero;
int m1 _Alignas(8) _Alignas(32);
_Generic(_Alignof(int), size_t: 1, default: 0) ok;
int main(void){
  _Alignas(64) int loc;
  int x;
  printf("%d %d %d %d %d\n", (int)alignof(struct S), (int)offsetof(struct S,x),
    (int)alignof(g64), (int)alignof(zero), (int)alignof(m1));
  printf("loc %d\n", (int)((char*)&loc - (char*)0) & 63);
  return _Alignof(x);
}
