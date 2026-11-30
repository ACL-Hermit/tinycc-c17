/* Test the C17 macros of <float.h> (5.2.4.2.2) and <limits.h>
   (5.2.4.2.1).

   <float.h> must provide the C11/C17 additions next to the C89 set:
   DECIMAL_DIG, FLT_DECIMAL_DIG, DBL_DECIMAL_DIG, LDBL_DECIMAL_DIG,
   FLT_TRUE_MIN, DBL_TRUE_MIN, LDBL_TRUE_MIN and the three *_HAS_SUBNORM
   macros, plus FLT_EVAL_METHOD.  <limits.h> must provide the types and
   values of CHAR_BIT ... ULLONG_MAX (from the system header when there is
   one, from the freestanding fallback otherwise).

   Values are checked at compile time (_Static_assert), at preprocessing
   time (#if/#error) and at run time (round trips through strtof()/
   strtod()/strtold()).  */

#if __STDC_VERSION__ < 201112L
#error "this test needs -std=c11 or -std=c17"
#endif

#include <float.h>
#include <limits.h>

/* tcc implements both __has_include and __has_include_next (tccpp.c); the
   latter is what include/limits.h uses to continue the search in the system
   include path.  If only __has_include existed, the #if in that header would
   die with "function-like macro '__has_include_next' is not defined".  */
#ifndef __has_include_next
#error "tcc must provide __has_include_next for include/limits.h"
#endif

/* The recipe in tests2/Makefile compiles this file a second time with
   "-nostdinc -I<tinycc>/include -DFALLBACK_ONLY".  Without a C library the
   "#include_next <limits.h>" of include/limits.h finds nothing, so the
   freestanding fallback definitions of include/limits.h are what gets
   checked here.  Only #if and _Static_assert are used: there is no libc.  */
/* 5.2.4.2.2p6: the integer-valued characteristics (FLT_RADIX, *_MANT_DIG,
   *_DIG, *_MIN_EXP, *_MAX_EXP, *_MIN_10_EXP, *_MAX_10_EXP, DECIMAL_DIG and
   the *_DECIMAL_DIG/_HAS_SUBNORM additions) are constant expressions that
   must be usable in #if.  The float-valued ones (FLT_MIN, ...) are not, so
   they are checked with _Static_assert below.  */
#if FLT_RADIX != 2
#error "FLT_RADIX must be 2"
#endif
#if !(FLT_MANT_DIG >= 6) || !(DBL_MANT_DIG >= 10) || !(LDBL_MANT_DIG >= 10)
#error "*_MANT_DIG"
#endif
#if !(FLT_DIG >= 6) || !(DBL_DIG >= 10) || !(LDBL_DIG >= 10)
#error "*_DIG"
#endif
#if !(FLT_DECIMAL_DIG >= 6) || !(DBL_DECIMAL_DIG >= 10) || !(LDBL_DECIMAL_DIG >= 10)
#error "*_DECIMAL_DIG"
#endif
#if FLT_DECIMAL_DIG != 9 || DBL_DECIMAL_DIG != 17
#error "IEEE-754 binary32/binary64 decimal digits"
#endif
#if !(DECIMAL_DIG >= LDBL_DECIMAL_DIG) || !(DECIMAL_DIG >= DBL_DECIMAL_DIG)
#error "DECIMAL_DIG must cover the widest type"
#endif
#if !(FLT_MIN_EXP < 0) || !(DBL_MIN_EXP < 0) || !(LDBL_MIN_EXP < 0)
#error "*_MIN_EXP"
#endif
#if !(FLT_MAX_EXP > 0) || !(DBL_MAX_EXP > 0) || !(LDBL_MAX_EXP > 0)
#error "*_MAX_EXP"
#endif
#if !(FLT_MIN_10_EXP < 0) || !(DBL_MIN_10_EXP < 0) || !(LDBL_MIN_10_EXP < 0)
#error "*_MIN_10_EXP"
#endif
#if !(FLT_MAX_10_EXP > 0) || !(DBL_MAX_10_EXP > 0) || !(LDBL_MAX_10_EXP > 0)
#error "*_MAX_10_EXP"
#endif
#if FLT_HAS_SUBNORM != 1 || DBL_HAS_SUBNORM != 1 || LDBL_HAS_SUBNORM != 1
#error "IEEE targets support subnormals"
#endif
#if FLT_EVAL_METHOD != 0 && FLT_EVAL_METHOD != 2
#error "FLT_EVAL_METHOD"
#endif
#if FLT_ROUNDS != 1
#error "FLT_ROUNDS is round-to-nearest"
#endif

/* Those same macros have type int; the *_EPSILON/_MIN/_MAX/_TRUE_MIN values
   have the type of their operand (float/double/long double) and keep it
   after the usual conversions of the floating constants.  */
_Static_assert(_Generic(FLT_RADIX, int: 1, default: 0), "FLT_RADIX is int");
_Static_assert(_Generic(FLT_MANT_DIG, int: 1, default: 0), "FLT_MANT_DIG is int");
_Static_assert(_Generic(DBL_MAX_10_EXP, int: 1, default: 0), "DBL_MAX_10_EXP is int");
_Static_assert(_Generic(LDBL_MIN_EXP, int: 1, default: 0), "LDBL_MIN_EXP is int");
_Static_assert(_Generic(DECIMAL_DIG, int: 1, default: 0), "DECIMAL_DIG is int");
_Static_assert(_Generic(FLT_DECIMAL_DIG, int: 1, default: 0), "FLT_DECIMAL_DIG is int");
_Static_assert(_Generic(FLT_HAS_SUBNORM, int: 1, default: 0), "FLT_HAS_SUBNORM is int");
_Static_assert(_Generic(FLT_MIN, float: 1, default: 0), "FLT_MIN is float");
_Static_assert(_Generic(FLT_TRUE_MIN, float: 1, default: 0), "FLT_TRUE_MIN is float");
_Static_assert(_Generic(DBL_MAX, double: 1, default: 0), "DBL_MAX is double");
_Static_assert(_Generic(DBL_TRUE_MIN, double: 1, default: 0), "DBL_TRUE_MIN is double");
_Static_assert(_Generic(LDBL_MAX, long double: 1, default: 0), "LDBL_MAX is long double");
_Static_assert(_Generic(LDBL_TRUE_MIN, long double: 1, default: 0),
               "LDBL_TRUE_MIN is long double");

/* 5.2.4.2.2: relations between the characteristics that hold for every
   supported type, checked without assuming a particular LDBL format.  */
_Static_assert(FLT_MANT_DIG < DBL_MANT_DIG, "float < double precision");
_Static_assert(LDBL_MANT_DIG >= DBL_MANT_DIG, "long double >= double precision");
_Static_assert(FLT_MIN_EXP > DBL_MIN_EXP, "double range at least as large");
_Static_assert(FLT_MAX_EXP < DBL_MAX_EXP, "float exponent < double exponent");
_Static_assert(LDBL_MAX_EXP >= DBL_MAX_EXP, "long double exponent >= double");
_Static_assert(DBL_MAX_10_EXP >= 37, "double covers ~1e38");
_Static_assert(LDBL_MAX_10_EXP >= 37, "long double covers ~1e38");
_Static_assert(FLT_DECIMAL_DIG > FLT_DIG, "round-trip digits exceed DIG");
_Static_assert(DBL_DECIMAL_DIG > DBL_DIG, "round-trip digits exceed DIG");
_Static_assert(LDBL_DECIMAL_DIG > LDBL_DIG, "round-trip digits exceed DIG");

#ifdef FALLBACK_ONLY

_Static_assert(CHAR_BIT == 8, "CHAR_BIT");
_Static_assert(SCHAR_MIN == -128 && SCHAR_MAX == 127, "schar");
_Static_assert(UCHAR_MAX == 255, "uchar");
/* CHAR_* follow the signedness of char; -funsigned-char defines
   __CHAR_UNSIGNED__ and must flip the fallback macros.  */
#ifdef EXPECT_UNSIGNED_CHAR
_Static_assert(CHAR_MIN == 0 && CHAR_MAX == 255, "char is unsigned");
#else
_Static_assert(CHAR_MIN == -128 && CHAR_MAX == 127, "char is signed");
#endif
_Static_assert(MB_LEN_MAX >= 1, "MB_LEN_MAX");
_Static_assert(SHRT_MIN == -32768 && SHRT_MAX == 32767, "short");
_Static_assert(USHRT_MAX == 65535, "ushort");
_Static_assert(INT_MIN == -2147483647 - 1 && INT_MAX == 2147483647, "int");
_Static_assert(UINT_MAX == 4294967295U, "uint");
_Static_assert(LLONG_MIN == -9223372036854775807LL - 1, "llong min");
_Static_assert(LLONG_MAX == 9223372036854775807LL, "llong max");
_Static_assert(ULLONG_MAX == 18446744073709551615ULL, "ullong max");
#if __SIZEOF_LONG__ == 8
_Static_assert(LONG_MIN == -9223372036854775807L - 1, "long min");
_Static_assert(LONG_MAX == 9223372036854775807L, "long max");
_Static_assert(ULONG_MAX == 18446744073709551615UL, "ulong max");
#else
_Static_assert(LONG_MIN == -2147483647L - 1, "long min");
_Static_assert(LONG_MAX == 2147483647L, "long max");
_Static_assert(ULONG_MAX == 4294967295UL, "ulong max");
#endif

/* 5.2.4.2.1p1: the macros have the promoted type of the corresponding
   object, so the short/char ones are int, LONG_* is long in every case.  */
_Static_assert(_Generic(CHAR_BIT, int: 1, default: 0), "CHAR_BIT is int");
_Static_assert(_Generic(SCHAR_MIN, int: 1, default: 0), "SCHAR_MIN is int");
_Static_assert(_Generic(SCHAR_MAX, int: 1, default: 0), "SCHAR_MAX is int");
_Static_assert(_Generic(UCHAR_MAX, int: 1, default: 0), "UCHAR_MAX is int");
_Static_assert(_Generic(CHAR_MIN, int: 1, default: 0), "CHAR_MIN is int");
_Static_assert(_Generic(CHAR_MAX, int: 1, default: 0), "CHAR_MAX is int");
_Static_assert(_Generic(SHRT_MIN, int: 1, default: 0), "SHRT_MIN is int");
_Static_assert(_Generic(SHRT_MAX, int: 1, default: 0), "SHRT_MAX is int");
_Static_assert(_Generic(USHRT_MAX, int: 1, default: 0), "USHRT_MAX is int");
_Static_assert(_Generic(INT_MIN, int: 1, default: 0), "INT_MIN is int");
_Static_assert(_Generic(INT_MAX, int: 1, default: 0), "INT_MAX is int");
_Static_assert(_Generic(UINT_MAX, unsigned int: 1, default: 0), "UINT_MAX");
_Static_assert(_Generic(LONG_MAX, long: 1, default: 0), "LONG_MAX is long");
_Static_assert(_Generic(LONG_MIN, long: 1, default: 0), "LONG_MIN is long");
_Static_assert(_Generic(ULONG_MAX, unsigned long: 1, default: 0), "ULONG_MAX");
_Static_assert(_Generic(LLONG_MAX, long long: 1, default: 0), "LLONG_MAX");
_Static_assert(_Generic(LLONG_MIN, long long: 1, default: 0), "LLONG_MIN");
_Static_assert(_Generic(ULLONG_MAX, unsigned long long: 1, default: 0),
               "ULLONG_MAX");

/* A *partial* system header (only CHAR_BIT, see tests2/Makefile) must be
   completed by the #ifndef fallbacks and must not shadow them: this is the
   case that a real /usr/include/limits.h hides completely.  */
#ifdef PARTIAL_SYS_HEADER
# ifndef STUB_LIMITS_H
#  error "the stub <limits.h> was not picked up by include_next"
# endif
_Static_assert(MB_LEN_MAX >= 1, "MB_LEN_MAX from the fallback");
_Static_assert(SHRT_MAX == 32767 && USHRT_MAX == 65535, "short from fallback");
_Static_assert(INT_MIN == -2147483647 - 1 && UINT_MAX == 4294967295U, "int");
_Static_assert(LLONG_MIN == -9223372036854775807LL - 1, "llong min");
_Static_assert(ULLONG_MAX == 18446744073709551615ULL, "ullong max");
_Static_assert(_Generic(USHRT_MAX, int: 1, default: 0), "USHRT_MAX is int");
_Static_assert(_Generic(UINT_MAX, unsigned int: 1, default: 0), "UINT_MAX");
_Static_assert(_Generic(ULONG_MAX, unsigned long: 1, default: 0), "ULONG_MAX");
#endif

/* <float.h> is the same header with and without a C library: the C11/C17
   additions and the per-type constants must all be there.  */
_Static_assert(FLT_RADIX == 2, "FLT_RADIX");
_Static_assert(FLT_DECIMAL_DIG == 9 && DBL_DECIMAL_DIG == 17,
               "FLT/DBL_DECIMAL_DIG");
_Static_assert(LDBL_DECIMAL_DIG >= LDBL_DIG + 1, "LDBL_DECIMAL_DIG");
_Static_assert(DECIMAL_DIG == LDBL_DECIMAL_DIG, "DECIMAL_DIG");
_Static_assert(FLT_HAS_SUBNORM == 1 && DBL_HAS_SUBNORM == 1
               && LDBL_HAS_SUBNORM == 1, "HAS_SUBNORM");
_Static_assert(FLT_TRUE_MIN > 0 && FLT_TRUE_MIN < FLT_MIN, "FLT_TRUE_MIN");
_Static_assert(DBL_TRUE_MIN > 0 && DBL_TRUE_MIN < DBL_MIN, "DBL_TRUE_MIN");
_Static_assert(LDBL_TRUE_MIN > 0 && LDBL_TRUE_MIN < LDBL_MIN, "LDBL_TRUE_MIN");
_Static_assert(_Generic(FLT_TRUE_MIN, float: 1, default: 0), "FLT_TRUE_MIN");
_Static_assert(_Generic(DBL_TRUE_MIN, double: 1, default: 0), "DBL_TRUE_MIN");
_Static_assert(_Generic(LDBL_TRUE_MIN, long double: 1, default: 0),
               "LDBL_TRUE_MIN");

int main(void) { return 0; }

#else /* !FALLBACK_ONLY: hosted build, everything below needs a C library.  */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- All required macros must exist.  Using them in #if also proves
   that they are integral constant expressions where C17 says so.  */
#if !defined(CHAR_BIT) || !defined(SCHAR_MIN) || !defined(SCHAR_MAX) \
 || !defined(UCHAR_MAX) || !defined(CHAR_MIN) || !defined(CHAR_MAX) \
 || !defined(MB_LEN_MAX) || !defined(SHRT_MIN) || !defined(SHRT_MAX) \
 || !defined(USHRT_MAX) || !defined(INT_MIN) || !defined(INT_MAX) \
 || !defined(UINT_MAX) || !defined(LONG_MIN) || !defined(LONG_MAX) \
 || !defined(ULONG_MAX) || !defined(LLONG_MIN) || !defined(LLONG_MAX) \
 || !defined(ULLONG_MAX)
#error "missing <limits.h> macro"
#endif

#if !defined(FLT_RADIX) || !defined(FLT_MANT_DIG) || !defined(FLT_DIG) \
 || !defined(FLT_EPSILON) || !defined(FLT_MIN_EXP) || !defined(FLT_MIN) \
 || !defined(FLT_MIN_10_EXP) || !defined(FLT_MAX_EXP) || !defined(FLT_MAX) \
 || !defined(FLT_MAX_10_EXP) || !defined(FLT_ROUNDS) \
 || !defined(FLT_EVAL_METHOD) || !defined(DECIMAL_DIG)
#error "missing C89/C99 <float.h> macro"
#endif

#if !defined(FLT_DECIMAL_DIG) || !defined(DBL_DECIMAL_DIG) \
 || !defined(LDBL_DECIMAL_DIG) || !defined(FLT_TRUE_MIN) \
 || !defined(DBL_TRUE_MIN) || !defined(LDBL_TRUE_MIN) \
 || !defined(FLT_HAS_SUBNORM) || !defined(DBL_HAS_SUBNORM) \
 || !defined(LDBL_HAS_SUBNORM)
#error "missing C11/C17 <float.h> macro"
#endif

/* ---- <limits.h>: values mandated by 5.2.4.2.1p1.  */
#if CHAR_BIT != 8
#error "CHAR_BIT must be 8 on the supported targets"
#endif
#if SCHAR_MIN != -128 || SCHAR_MAX != 127 || UCHAR_MAX != 255
#error "signed/unsigned char range"
#endif
#if SHRT_MIN != -32768 || SHRT_MAX != 32767 || USHRT_MAX != 65535
#error "short range"
#endif
#if INT_MAX != 2147483647 || UINT_MAX != 4294967295U
#error "int range"
#endif
#if INT_MIN != -INT_MAX - 1
#error "INT_MIN is not -INT_MAX-1"
#endif
#if LLONG_MIN != -LLONG_MAX - 1
#error "LLONG_MIN is not -LLONG_MAX-1"
#endif
/* CHAR_MIN/CHAR_MAX follow the signedness of char, which is selectable
   at compile time (-funsigned-char defines __CHAR_UNSIGNED__).  */
#ifdef EXPECT_UNSIGNED_CHAR
# if CHAR_MIN != 0 || CHAR_MAX != UCHAR_MAX
# error "CHAR_* must be unsigned in -funsigned-char mode"
# endif
#else
# if CHAR_MIN != SCHAR_MIN || CHAR_MAX != SCHAR_MAX
# error "CHAR_* must be signed by default"
# endif
#endif
#if LONG_MIN != -LONG_MAX - 1
#error "LONG_MIN is not -LONG_MAX-1"
#endif
#if LONG_MAX < INT_MAX
#error "LONG_MAX must be at least INT_MAX"
#endif
#if ULONG_MAX / 2 != LONG_MAX
#error "ULONG_MAX is not 2*LONG_MAX+1"
#endif
#if ULLONG_MAX != 2ULL * LLONG_MAX + 1ULL
#error "ULLONG_MAX is not 2*LLONG_MAX+1"
#endif
#if MB_LEN_MAX < 1
#error "MB_LEN_MAX"
#endif
#if CHAR_BIT != 8
#error "CHAR_BIT"
#endif
#if SHRT_MIN != -SHRT_MAX - 1 || USHRT_MAX != 2U * SHRT_MAX + 1U
#error "short range"
#endif
#if UCHAR_MAX != 2U * SCHAR_MAX + 1U
#error "char range"
#endif

_Static_assert(CHAR_BIT == 8, "CHAR_BIT");
_Static_assert(SCHAR_MAX == 127 && SCHAR_MIN == -128, "schar");
_Static_assert(UCHAR_MAX == 255, "uchar");
_Static_assert(SHRT_MAX == 32767 && SHRT_MIN == -32768, "short");
_Static_assert(USHRT_MAX == 65535, "ushort");
_Static_assert(INT_MAX == 2147483647 && INT_MIN == -2147483647 - 1, "int");
_Static_assert(UINT_MAX == 4294967295U, "uint");
_Static_assert(LLONG_MAX == 9223372036854775807LL, "llong max");
_Static_assert(LLONG_MIN == -9223372036854775807LL - 1, "llong min");
_Static_assert(ULLONG_MAX == 18446744073709551615ULL, "ullong max");
_Static_assert(MB_LEN_MAX >= 1, "MB_LEN_MAX");

/* 5.2.4.2.1p1: each macro has the type of the corresponding object after
   the integer promotions, so LONG_* are long and ULONG_MAX is unsigned
   long whatever the width of long is (never int, long long or unsigned
   long long).  */
_Static_assert(_Generic(CHAR_BIT, int: 1, default: 0), "CHAR_BIT is int");
_Static_assert(_Generic(SCHAR_MAX, int: 1, default: 0), "SCHAR_MAX is int");
_Static_assert(_Generic(UCHAR_MAX, int: 1, default: 0), "UCHAR_MAX is int");
_Static_assert(_Generic(INT_MAX, int: 1, default: 0), "INT_MAX is int");
_Static_assert(_Generic(UINT_MAX, unsigned int: 1, default: 0),
               "UINT_MAX is unsigned int");
_Static_assert(_Generic(LONG_MAX, long: 1, default: 0), "LONG_MAX is long");
_Static_assert(_Generic(LONG_MIN, long: 1, default: 0), "LONG_MIN is long");
_Static_assert(_Generic(ULONG_MAX, unsigned long: 1, default: 0),
               "ULONG_MAX is unsigned long");
_Static_assert(_Generic(LLONG_MAX, long long: 1, default: 0),
               "LLONG_MAX is long long");
_Static_assert(_Generic(ULLONG_MAX, unsigned long long: 1, default: 0),
               "ULLONG_MAX is unsigned long long");
_Static_assert(sizeof(LONG_MAX) == sizeof(long), "LONG_MAX width");
_Static_assert(sizeof(ULONG_MAX) == sizeof(long), "ULONG_MAX width");

/* ---- <float.h>: the C17 additions are consistent with the C89 set.  */
#if FLT_RADIX != 2
#error "FLT_RADIX must be 2"
#endif
#if FLT_DECIMAL_DIG != 9 || DBL_DECIMAL_DIG != 17
#error "FLT/DBL_DECIMAL_DIG"
#endif

_Static_assert(FLT_RADIX == 2, "FLT_RADIX");
_Static_assert(FLT_MANT_DIG == 24 && FLT_DIG == 6, "float precision");
_Static_assert(DBL_MANT_DIG == 53 && DBL_DIG == 15, "double precision");
_Static_assert(FLT_DECIMAL_DIG == 9, "FLT_DECIMAL_DIG");
_Static_assert(DBL_DECIMAL_DIG == 17, "DBL_DECIMAL_DIG");

/* *_DECIMAL_DIG: digits for an exact round trip; at least _DIG + 1
   because the round trip needs one digit more than the decimal precision,
   and never more than what the mantissa can express.  */
_Static_assert(FLT_DECIMAL_DIG >= FLT_DIG + 1, "FLT_DECIMAL_DIG vs FLT_DIG");
_Static_assert(DBL_DECIMAL_DIG >= DBL_DIG + 1, "DBL_DECIMAL_DIG vs DBL_DIG");
_Static_assert(LDBL_DECIMAL_DIG >= LDBL_DIG + 1, "LDBL_DECIMAL_DIG");
_Static_assert(FLT_DECIMAL_DIG <= 24 && DBL_DECIMAL_DIG <= 53
               && LDBL_DECIMAL_DIG <= 113, "DECIMAL_DIG bound by MANT_DIG");

/* DECIMAL_DIG describes the widest supported type, i.e. long double.  */
_Static_assert(DECIMAL_DIG == LDBL_DECIMAL_DIG, "DECIMAL_DIG == LDBL one");
_Static_assert(DECIMAL_DIG >= DBL_DECIMAL_DIG, "DECIMAL_DIG widest");

/* FLT_EVAL_METHOD is -1, 0, 1 or 2 (5.2.4.2.2p9).  */
_Static_assert(FLT_EVAL_METHOD >= -1 && FLT_EVAL_METHOD <= 2,
               "FLT_EVAL_METHOD range");
_Static_assert(FLT_ROUNDS >= -1 && FLT_ROUNDS <= 3, "FLT_ROUNDS range");

/* *_HAS_SUBNORM is -1, 0 or 1, and *_TRUE_MIN is the smallest positive
   value: strictly below the smallest normalized one.  */
_Static_assert(FLT_HAS_SUBNORM >= -1 && FLT_HAS_SUBNORM <= 1, "FLT_HAS_SUBNORM");
_Static_assert(DBL_HAS_SUBNORM >= -1 && DBL_HAS_SUBNORM <= 1, "DBL_HAS_SUBNORM");
_Static_assert(LDBL_HAS_SUBNORM >= -1 && LDBL_HAS_SUBNORM <= 1, "LDBL_HAS_SUBNORM");
_Static_assert(FLT_TRUE_MIN > 0 && FLT_TRUE_MIN < FLT_MIN, "FLT_TRUE_MIN");
_Static_assert(DBL_TRUE_MIN > 0 && DBL_TRUE_MIN < DBL_MIN, "DBL_TRUE_MIN");
_Static_assert(LDBL_TRUE_MIN > 0 && LDBL_TRUE_MIN < LDBL_MIN, "LDBL_TRUE_MIN");
_Static_assert(FLT_EPSILON > 0 && FLT_EPSILON < 1, "FLT_EPSILON");
_Static_assert(DBL_EPSILON > 0 && DBL_EPSILON < 1, "DBL_EPSILON");
_Static_assert(LDBL_EPSILON > 0 && LDBL_EPSILON < 1, "LDBL_EPSILON");
_Static_assert(FLT_MIN_EXP < FLT_MAX_EXP, "FLT exponents");
_Static_assert(DBL_MIN_EXP < DBL_MAX_EXP, "DBL exponents");
_Static_assert(LDBL_MIN_EXP < LDBL_MAX_EXP, "LDBL exponents");

/* The constants have the type of the corresponding type: FLT_* are
   float, DBL_* are double, LDBL_* are long double (5.2.4.2.2p5).  */
_Static_assert(_Generic(FLT_MAX, float: 1, default: 0), "FLT_MAX is float");
_Static_assert(_Generic(FLT_EPSILON, float: 1, default: 0), "FLT_EPSILON float");
_Static_assert(_Generic(FLT_TRUE_MIN, float: 1, default: 0), "FLT_TRUE_MIN float");
_Static_assert(_Generic(DBL_MAX, double: 1, default: 0), "DBL_MAX is double");
_Static_assert(_Generic(DBL_TRUE_MIN, double: 1, default: 0), "DBL_TRUE_MIN");
_Static_assert(_Generic(LDBL_MAX, long double: 1, default: 0), "LDBL_MAX");
_Static_assert(_Generic(LDBL_TRUE_MIN, long double: 1, default: 0),
               "LDBL_TRUE_MIN");

/* The remaining float constants: FLT_MIN/DBL_MIN/... are float or double,
   the integer-valued macros are plain int (5.2.4.2.2p5-p9).  */
_Static_assert(_Generic(FLT_MIN, float: 1, default: 0), "FLT_MIN is float");
_Static_assert(_Generic(DBL_MIN, double: 1, default: 0), "DBL_MIN is double");
_Static_assert(_Generic(DBL_EPSILON, double: 1, default: 0), "DBL_EPSILON");
_Static_assert(_Generic(LDBL_MIN, long double: 1, default: 0), "LDBL_MIN");
_Static_assert(_Generic(LDBL_EPSILON, long double: 1, default: 0),
               "LDBL_EPSILON");
_Static_assert(_Generic(FLT_RADIX, int: 1, default: 0), "FLT_RADIX is int");
_Static_assert(_Generic(FLT_ROUNDS, int: 1, default: 0), "FLT_ROUNDS is int");
_Static_assert(_Generic(FLT_EVAL_METHOD, int: 1, default: 0),
               "FLT_EVAL_METHOD is int");
_Static_assert(_Generic(FLT_DECIMAL_DIG, int: 1, default: 0),
               "FLT_DECIMAL_DIG is int");
_Static_assert(_Generic(DBL_DECIMAL_DIG, int: 1, default: 0),
               "DBL_DECIMAL_DIG is int");
_Static_assert(_Generic(LDBL_DECIMAL_DIG, int: 1, default: 0),
               "LDBL_DECIMAL_DIG is int");
_Static_assert(_Generic(DECIMAL_DIG, int: 1, default: 0),
               "DECIMAL_DIG is int");
_Static_assert(_Generic(FLT_HAS_SUBNORM, int: 1, default: 0),
               "FLT_HAS_SUBNORM is int");
_Static_assert(_Generic(DBL_HAS_SUBNORM, int: 1, default: 0),
               "DBL_HAS_SUBNORM is int");
_Static_assert(_Generic(LDBL_HAS_SUBNORM, int: 1, default: 0),
               "LDBL_HAS_SUBNORM is int");

/* The long double constants describe the representation that this target
   actually has: 8-byte long double is binary64, 16-byte x87 is the 64-bit
   mantissa format and 16-byte AArch64/RISC-V is binary128.  */
_Static_assert(sizeof(long double) != 8
               || (LDBL_MANT_DIG == 53 && LDBL_DIG == 15
                   && LDBL_DECIMAL_DIG == 17), "8-byte long double");
_Static_assert(LDBL_DECIMAL_DIG == 17 || LDBL_DECIMAL_DIG == 21
               || LDBL_DECIMAL_DIG == 36, "LDBL_DECIMAL_DIG value");

/* ---- Run-time checks.  */
static int failures;

static void check(const char *what, int cond)
{
    if (!cond) {
        printf("FAIL: %s\n", what);
        ++failures;
    }
}

/* Format v with n significant digits and read it back.  A correct
   *_DECIMAL_DIG makes the round trip exact.  */
static void roundtrip_f(float v, int n, const char *what)
{
    char buf[64];
    snprintf(buf, sizeof buf, "%.*g", n, (double)v);
    check(what, strtof(buf, NULL) == v);
}

static void roundtrip_d(double v, int n, const char *what)
{
    char buf[64];
    snprintf(buf, sizeof buf, "%.*g", n, v);
    check(what, strtod(buf, NULL) == v);
}

static void roundtrip_ld(long double v, int n, const char *what)
{
    char buf[64];
    snprintf(buf, sizeof buf, "%.*Lg", n, v);
    check(what, strtold(buf, NULL) == v);
}

int main(void)
{
    /* Preprocessing-time use of the new macros in #if.  */
#if FLT_HAS_SUBNORM != 1 || DBL_HAS_SUBNORM != 1
#error "the targets supported by tcc implement subnormals"
#endif

    /* The subnormal-representation macros agree with the constants: if
       subnormals exist, TRUE_MIN is smaller than MIN by more than one
       epsilon step of the smallest exponent.  */
    /* Dividing the smallest subnormal by two underflows to zero; the
       volatile objects force the store (and hence the rounding).  */
    {
        volatile float zf = 0.0f, hf = FLT_TRUE_MIN / 2.0f;
        volatile double zd = 0.0, hd = DBL_TRUE_MIN / 2.0;
        volatile long double zl = 0.0L, hl = LDBL_TRUE_MIN / 2.0L;
        check("FLT_TRUE_MIN / 2 == 0", hf == zf);
        check("DBL_TRUE_MIN / 2 == 0", hd == zd);
        check("LDBL_TRUE_MIN / 2 == 0", hl == zl);
    }
    check("FLT_TRUE_MIN is the smallest subnormal",
          FLT_TRUE_MIN * 2 > FLT_TRUE_MIN && FLT_TRUE_MIN == FLT_MIN / 0x1p23f);
    check("LDBL_MANT_DIG matches sizeof(long double)",
          sizeof(long double) != 8 || LDBL_MANT_DIG == 53);
    check("LDBL_MANT_DIG is a known format",
          LDBL_MANT_DIG == 53 || LDBL_MANT_DIG == 64 || LDBL_MANT_DIG == 113);
    check("LDBL_DECIMAL_DIG matches the format",
          (LDBL_MANT_DIG == 53 && LDBL_DECIMAL_DIG == 17)
          || (LDBL_MANT_DIG == 64 && LDBL_DECIMAL_DIG == 21)
          || (LDBL_MANT_DIG == 113 && LDBL_DECIMAL_DIG == 36));
    check("char range follows signedness",
          CHAR_MIN == (CHAR_MAX == 255 ? 0 : -128));
    if (sizeof(long double) == 8)
        check("long double is limited like double",
              LDBL_MAX == (long double)DBL_MAX
              && LDBL_EPSILON == (long double)DBL_EPSILON);

    check("FLT_TRUE_MIN twice is larger",
          FLT_TRUE_MIN * 2 > FLT_TRUE_MIN);
    check("DBL_TRUE_MIN twice is larger",
          DBL_TRUE_MIN * 2 > DBL_TRUE_MIN);
    check("LDBL_TRUE_MIN twice is larger",
          LDBL_TRUE_MIN * 2 > LDBL_TRUE_MIN);
    check("FLT_TRUE_MIN is in the subnormal range",
          FLT_TRUE_MIN * (float)0x1p23f > 0);
    check("FLT_MAX is maximal",
          FLT_MAX * 2 > FLT_MAX && FLT_MAX / 2 < FLT_MAX);
    check("DBL_MAX is maximal",
          DBL_MAX * 2 > DBL_MAX && DBL_MAX / 2 < DBL_MAX);
    check("LDBL_MAX is maximal",
          LDBL_MAX * 2 > LDBL_MAX && LDBL_MAX / 2 < LDBL_MAX);

    /* *_DECIMAL_DIG is exactly the number of digits needed and enough for
       a round trip through the text representation.  */
    roundtrip_f(FLT_EPSILON, FLT_DECIMAL_DIG, "FLT_EPSILON round trip");
    roundtrip_f(FLT_MAX, FLT_DECIMAL_DIG, "FLT_MAX round trip");
    roundtrip_f(FLT_TRUE_MIN, FLT_DECIMAL_DIG, "FLT_TRUE_MIN round trip");
    roundtrip_f(1.0f / 3.0f, FLT_DECIMAL_DIG, "float 1/3 round trip");
    roundtrip_d(DBL_EPSILON, DBL_DECIMAL_DIG, "DBL_EPSILON round trip");
    roundtrip_d(DBL_MAX, DBL_DECIMAL_DIG, "DBL_MAX round trip");
    roundtrip_d(DBL_TRUE_MIN, DBL_DECIMAL_DIG, "DBL_TRUE_MIN round trip");
    roundtrip_d(1.0 / 3.0, DBL_DECIMAL_DIG, "double 1/3 round trip");
    roundtrip_ld(LDBL_EPSILON, LDBL_DECIMAL_DIG, "LDBL_EPSILON round trip");
    roundtrip_ld(LDBL_MAX, LDBL_DECIMAL_DIG, "LDBL_MAX round trip");
    roundtrip_ld(LDBL_TRUE_MIN, LDBL_DECIMAL_DIG, "LDBL_TRUE_MIN round trip");

    /* One digit less is not enough for every value, which confirms the
       macro is not simply "digits + 1" for all types.  At least the
       relation _DIG < _DECIMAL_DIG must hold.  */
    check("FLT_DIG < FLT_DECIMAL_DIG", FLT_DIG < FLT_DECIMAL_DIG);
    check("DBL_DIG < DBL_DECIMAL_DIG", DBL_DIG < DBL_DECIMAL_DIG);
    check("LDBL_DIG < LDBL_DECIMAL_DIG", LDBL_DIG < LDBL_DECIMAL_DIG);

    /* <limits.h> at run time: two's complement boundaries and the
       unsigned maxima.  */
    check("char is 8 bits", (int)sizeof(char) * CHAR_BIT == 8);
    check("short range", (long long)SHRT_MAX + 1 == 32768LL);
    check("int range", (long long)INT_MAX + 1 == 2147483648LL);
    check("int min", (long long)INT_MIN == -2147483648LL);
    check("uint max", (unsigned long long)UINT_MAX == 4294967295ULL);
    check("long min", LONG_MIN == -LONG_MAX - 1);
    check("ulong max", ULONG_MAX == (unsigned long)-1);
    check("llong min", LLONG_MIN == -LLONG_MAX - 1);
    check("ullong max", ULLONG_MAX == (unsigned long long)-1);
    check("ullong max is twice llong max", ULLONG_MAX == 2ULL * LLONG_MAX + 1);
    check("long range matches sizeof",
          sizeof(long) == 8
            ? LONG_MAX == 9223372036854775807L
            : LONG_MAX == 2147483647L);
    check("ULONG_MAX is exact",
          sizeof(long) == 8
            ? ULONG_MAX == 18446744073709551615UL
            : ULONG_MAX == 4294967295UL);
    check("INT_MIN is representable", INT_MIN < 0 && -INT_MIN < 0);

    if (failures)
        return 1;

    /* No target-varying numbers here: .expect is compared verbatim on every
       architecture, where LDBL_MANT_DIG is 53, 64 or 113.  */
    printf("float/limits OK (__STDC_VERSION__ %ldL)\n",
           (long)__STDC_VERSION__);
    return 0;
}

#endif /* !FALLBACK_ONLY */
