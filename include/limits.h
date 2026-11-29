#ifndef _LIMITS_H_
#define _LIMITS_H_

/*
 * tcc uses the C library's <limits.h> as far as there is one: it already
 * provides all the limits required by C17, together with the POSIX/BSD
 * extensions.  This header only continues the search in the system include
 * path and then fills in the C17 macros that may be missing from a
 * freestanding environment.
 */
#if defined __has_include
# if __has_include_next(<limits.h>)
#  include_next <limits.h>
# endif
#else
# include_next <limits.h>
#endif

/* ISO C17 5.2.4.2.1 - only defined here if the system header didn't. */
#ifndef CHAR_BIT
#define CHAR_BIT 8
#endif
#ifndef SCHAR_MIN
#define SCHAR_MIN (-128)
#endif
#ifndef SCHAR_MAX
#define SCHAR_MAX 127
#endif
#ifndef UCHAR_MAX
#define UCHAR_MAX 255
#endif
#ifndef CHAR_MIN
#ifdef __CHAR_UNSIGNED__
#define CHAR_MIN 0
#else
#define CHAR_MIN SCHAR_MIN
#endif
#endif
#ifndef CHAR_MAX
#ifdef __CHAR_UNSIGNED__
#define CHAR_MAX UCHAR_MAX
#else
#define CHAR_MAX SCHAR_MAX
#endif
#endif
#ifndef MB_LEN_MAX
#define MB_LEN_MAX 16
#endif
#ifndef SHRT_MIN
#define SHRT_MIN (-32768)
#endif
#ifndef SHRT_MAX
#define SHRT_MAX 32767
#endif
#ifndef USHRT_MAX
#define USHRT_MAX 65535
#endif
#ifndef INT_MIN
#define INT_MIN (-2147483647 - 1)
#endif
#ifndef INT_MAX
#define INT_MAX 2147483647
#endif
#ifndef UINT_MAX
#define UINT_MAX 4294967295U
#endif
#ifndef LLONG_MIN
#define LLONG_MIN (-9223372036854775807LL - 1)
#endif
#ifndef LLONG_MAX
#define LLONG_MAX 9223372036854775807LL
#endif
#ifndef ULLONG_MAX
#define ULLONG_MAX 18446744073709551615ULL
#endif
/* C17 5.2.4.2.1p1: each macro has the type of the corresponding object
   after the integer promotions, i.e. LONG_* are long and ULONG_MAX is
   unsigned long, whatever the width of long is.  The values must not be
   spelled as int, long long or unsigned long long constants, and they
   must be representable in that type, hence the width test.  */
#ifndef LONG_MIN
#if __SIZEOF_LONG__ == 8
#define LONG_MIN (-9223372036854775807L - 1)
#else
#define LONG_MIN (-2147483647L - 1)
#endif
#endif
#ifndef LONG_MAX
#if __SIZEOF_LONG__ == 8
#define LONG_MAX 9223372036854775807L
#else
#define LONG_MAX 2147483647L
#endif
#endif
#ifndef ULONG_MAX
#if __SIZEOF_LONG__ == 8
#define ULONG_MAX 18446744073709551615UL
#else
#define ULONG_MAX 4294967295UL
#endif
#endif

#endif /* _LIMITS_H_ */
