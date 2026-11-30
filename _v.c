#include <stdio.h>
#include <stddef.h>
#include <assert.h>
int main(void){
  int a=1,b=2;
  printf("1: %zu\n", sizeof(int[a++][b++]));
  printf("a=%d b=%d\n",a,b);
  int n=3; int (*p)[n]=0; n=10;
  printf("2: %zu %zu\n", sizeof(*p), sizeof(p));
  { int i=0; sizeof(p++); printf("3: i? p=%d\n", i); }
  n=3;
  { int k=0; printf("4: %zu\n", sizeof(p++)); printf("5: k=%d\n",k); }
  { int n2=2; int m2=4; int i=0;
    printf("6: %zu %zu %zu %zu\n", sizeof(int[n2++][m2++]), (size_t)n2,(size_t)m2, sizeof(int (*(*)[n2++])[m2++]));
    n2=2;m2=4;
    printf("7: %zu %zu %zu\n", sizeof(int (*)[n2++]), (size_t)n2, sizeof(int(*)[m2++]));
  }
  { int n3=4; typedef int vla_t[n3++]; printf("8: %zu %zu %zu\n", sizeof(vla_t), sizeof(vla_t), (size_t)n3); }
  { int n4=5; int arr[n4]; n4=7; printf("9: %zu %zu\n", sizeof(arr), sizeof(arr[0])); }
  { int n5=2,m5=3; int aa[n5][m5];
    printf("10: %zu %zu %zu\n", sizeof(aa), sizeof(aa[0]), sizeof(aa[1])); }
  { int n6=2,m6=3; int aa[n6][m6]; int i=0; size_t s=sizeof(aa[i++]); printf("11: %zu i=%d\n",s,i);
    int j=0; s=sizeof(aa[0][j++]); printf("12: %zu j=%d\n",s,j);}
  { int n7=3; int (*q)[n7]; int d=0; q=(void*)0; printf("13: %zu\n", sizeof(*q++)); printf("14: d=%d\n", q!=0); }
  { int n8=3; int (*q)[n8]=0; printf("15: %p\n", (void*)(q+1)); }
  return 0;
}
