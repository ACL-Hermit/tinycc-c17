#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stddef.h>
#include <wchar.h>
#define T(x) _Generic((x), int:1, unsigned:2, long:3, unsigned long:4, long long:5, unsigned long long:6, default:0)
int main(void){
 printf("int8_t=%d fast16=%d fast32=%d int64=%d\n", T((int8_t)0), T((int_fast16_t)0), T((int_fast32_t)0), T((int64_t)0));
 printf("INT8_MAX=%d UINT8_MAX=%d UINT16_MAX=%d UINT32_MAX=%d INT64_MAX=%d UINT64_MAX=%d\n",
  T(INT8_MAX),T(UINT8_MAX),T(UINT16_MAX),T(UINT32_MAX),T(INT64_MAX),T(UINT64_MAX));
 printf("INT64_C=%d UINT64_C=%d UINT8_C=%d INT8_C=%d INTMAX_C=%d\n",
  T(INT64_C(0)),T(UINT64_C(0)),T(UINT8_C(0)),T(INT8_C(0)),T(INTMAX_C(0)));
 printf("SIZE_MAX=%d PTRDIFF_MAX=%d WCHAR_MAX=%d WINT_MAX=%d SIG_ATOMIC_MAX=%d\n",
  T(SIZE_MAX),T(PTRDIFF_MAX),T(WCHAR_MAX),T(WINT_MAX),T(SIG_ATOMIC_MAX));
 printf("PTR %s FAST16 %s LEAST16 %s\n", PRIdPTR, PRIdFAST16, PRIdLEAST16);
 return 0;
}
