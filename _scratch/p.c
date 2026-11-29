#include <stdatomic.h>
#include <stdio.h>
int main(void){
  int arr[4]={10,20,30,40};
  int * _Atomic p = arr;
  int *old = atomic_fetch_add(&p, 2);
  printf("old=%td new-p=%td val=%d\n", old-arr, p-arr, *p);
  old = atomic_fetch_sub(&p, 1);
  printf("old=%td new-p=%td val=%d\n", old-arr, p-arr, *p);
  return 0;
}
