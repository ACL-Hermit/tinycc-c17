#include <stdio.h>
#define S1(...) #__VA_ARGS__
#define S2(a, ...) #a "|" #__VA_ARGS__
#define N(...) __VA_ARGS__
#define CNT(...) CNT_(__VA_ARGS__,5,4,3,2,1,0)
#define CNT_(a,b,c,d,e,f,N,...) N
#define STR(...) #__VA_ARGS__
#define CAT(a,b) a##b
#define XCAT(a,...) a##__VA_ARGS__
#define G(a,...) g(a)
int main(void){
  printf("1:[%s]\n", S1());
  printf("2:[%s]\n", S1(a,b,c));
  printf("3:[%s]\n", S2(x));
  printf("4:[%s]\n", S2(x,y,z));
  printf("5:[%s]\n", STR(a, b,  c));
  printf("6:%d\n", CNT());
  printf("7:%d\n", CNT(a));
  printf("8:%d\n", CNT(a,b,c));
  return 0;
}
