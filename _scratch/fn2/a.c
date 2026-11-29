#include <stdio.h>
static inline const char *si(void) { return __func__; }
inline const char *ii(void) { return __func__; }
static const char *sf(void) { static const char *p = __func__; return p; }
const char *plain(void) { return __func__; }
int main(void){
  const char *a = __func__;
  { const char *b = __func__; printf("nest %s %d\n", b, a==b); }
  printf("nest %d %d\n", a==__func__, (int)sizeof(__func__));
  printf("%s %s %s %s\n", si(), ii(), sf(), plain());
  printf("gen:%d\n", _Generic(__func__, char*:1, const char*:2, default:3));
  printf("genarr:%d\n", _Generic(&__func__, const char(*)[5]:1, char(*)[5]:2, default:3));
  return 0;
}
