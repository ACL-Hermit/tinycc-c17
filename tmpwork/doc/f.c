#include <stdio.h>
#include <stddef.h>
#include <stdalign.h>
#include <assert.h>
#include <stdnoreturn.h>
int main(void){
  printf("STDC_VERSION=%ld\n", (long)__STDC_VERSION__);
#ifdef __STDC_NO_VLA__
  printf("NO_VLA=%d\n", __STDC_NO_VLA__);
#else
  printf("NO_VLA undefined\n");
#endif
#ifdef __STDC_NO_ATOMICS__
  printf("NO_ATOMICS=%d\n", __STDC_NO_ATOMICS__);
#endif
  _Static_assert(sizeof(int)==4, "int");
  static_assert(sizeof(long)>=4, "long via assert.h");
  printf("alignof max_align_t=%zu alignof(double)=%zu\n", alignof(max_align_t), _Alignof(double));
  _Alignas(16) char buf[3];
  printf("alignas ok\n");
  int i=2; double d=1.0; const char*s="x";
  printf("generic=%d\n", _Generic(i, int:1, double:2, default:3));
  printf("generic=%d\n", _Generic(d, int:1, double:2, default:3));
  printf("generic=%d\n", _Generic(s, int:1, char*:2, default:3));
  printf("u8=%zu u16=%zu u32=%zu L=%zu\n", sizeof(u8"h\u00e9"), sizeof(u"\u00e9"), sizeof(U"\U0001F600"), sizeof(L"x"));
  printf("ucn=%s\n", u8"a\u00e9b");
  return 0;
}
