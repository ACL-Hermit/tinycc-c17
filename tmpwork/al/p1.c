#include <stdio.h>
#include <stddef.h>
#include <stdalign.h>
_Alignas(64) int g1;
_Alignas(32) int g2 = 7;
_Alignas(double) char g3;
_Alignas(0) int g4;
struct S { char c; _Alignas(16) int x; };
struct T { _Alignas(64) char c; };
static _Alignas(32) char buf[3];
typedef struct { char c; } A;
struct U { char c; _Alignas(A) int x; };
int main(void){
  _Alignas(64) int loc = 1;
  alignas(16) char l2[5];
  struct S s;
  printf("g1%%64=%d g2%%32=%d g3%%8=%d\n", (int)((size_t)&g1%64), (int)((size_t)&g2%32), (int)((size_t)&g3%8));
  printf("g4align=%d bufalign=%d loc%%64=%d l2%%16=%d\n", (int)_Alignof(g4), (int)_Alignof(buf), (int)((size_t)&loc%64), (int)((size_t)l2%16));
  printf("S off=%d align=%d size=%d Tsize=%d Talign=%d Uoff=%d\n", (int)offsetof(struct S,x),(int)_Alignof(struct S),(int)sizeof(struct S),(int)sizeof(struct T),(int)_Alignof(struct T),(int)offsetof(struct U,x));
  printf("sizeof_alignof=%d generic=%d\n", (int)sizeof(_Alignof(int)), _Generic(_Alignof(int), size_t: 1, default: 0));
  printf("ald=%d alc=%d alarr=%d\n", (int)_Alignof(long double), (int)_Alignof(char), (int)_Alignof(char[10]));
  printf("defs %d %d\n", __alignas_is_defined, __alignof_is_defined);
  (void)s; return 0;
}
