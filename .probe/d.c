#include <stddef.h>
#ifdef __STRICT_ANSI__
int strict = 1;
#else
#error not strict
#endif
int main(void){
#if defined(alloca) || defined(ssize_t) || defined(intptr_t) || defined(uintptr_t)
  return 1;
#else
  return 0;
#endif
}
