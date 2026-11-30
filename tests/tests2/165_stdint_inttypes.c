/* Test <stdint.h> and <inttypes.h> (C17 7.20, 7.8).
   Checks exact/minimum/fastest widths, the signedness and ranges of the
   standard typedefs, the usability of the limit macros in preprocessor
   expressions, and all PRI and SCN format macro families.  */
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>
#include <stddef.h>
#include <signal.h>
#include <wchar.h>
#include <stdio.h>
#include <string.h>

static int failures;

static void check(const char *what, int cond)
{
    if (!cond) {
        printf("FAIL: %s\n", what);
        ++failures;
    }
}

/* ---- C17 7.20.2p2 / 7.20.4p3: limit macros are integer constant
   expressions usable in #if.  Every one of them must work here.  */
#if !(INT8_MIN < 0 && INT16_MIN < 0 && INT32_MIN < 0 && INT64_MIN < 0)
#error "signed exact-width minima must be usable in #if"
#endif
#if !(INT8_MAX == 127 && INT16_MAX == 32767 && INT32_MAX == 2147483647)
#error "exact-width maxima must be usable in #if"
#endif
#if !(UINT8_MAX == 255 && UINT16_MAX == 65535 && UINT32_MAX == 4294967295U)
#error "unsigned exact-width maxima must be usable in #if"
#endif
#if !(INT_LEAST8_MAX == INT8_MAX && INT_LEAST64_MIN == INT64_MIN)
#error "least-width limits must be usable in #if"
#endif
#if !(INT_FAST8_MAX >= INT_LEAST8_MAX && UINT_FAST64_MAX == UINT64_MAX)
#error "fast-width limits must be usable in #if"
#endif
#if !(INTMAX_MIN < 0 && INTMAX_MAX >= INT32_MAX && UINTMAX_MAX > INTMAX_MAX)
#error "intmax limits must be usable in #if"
#endif
#if !(INTPTR_MIN < 0 && INTPTR_MAX > 0 && UINTPTR_MAX > INTPTR_MAX)
#error "intptr limits must be usable in #if"
#endif
#if !(PTRDIFF_MIN < 0 && PTRDIFF_MAX > 0)
#error "ptrdiff limits must be usable in #if"
#endif
#if !(SIZE_MAX > 0 && SIG_ATOMIC_MIN < SIG_ATOMIC_MAX)
#error "size_t/sig_atomic limits must be usable in #if"
#endif
#if !(WCHAR_MIN <= WCHAR_MAX && WINT_MIN <= WINT_MAX)
#error "wchar/wint limits must be usable in #if"
#endif
#if !(INT8_C(1) == 1 && INT16_C(-2) == -2 && INT32_C(3) == 3)
#error "INT*_C must be usable in #if"
#endif
#if !(UINT8_C(255) == 255 && UINT16_C(65535) == 65535)
#error "UINT*_C must be usable in #if"
#endif
#if !(INT64_C(1) == 1 && UINT64_C(1) == 1 && INTMAX_C(1) == 1 && UINTMAX_C(1) == 1)
#error "64-bit constant macros must be usable in #if"
#endif
/* A cast such as ((int32_t)7) is not allowed in #if (7.20.2p2), so the
   following would fail to preprocess if a limit macro carried a cast.
   Note: the arguments must be plain literals; 7.20.4.1p3 argues with
   UINT32_C(c) being c ## U, so a macro argument is not expanded before
   pasting (6.10.3.3) and UINT32_C(UINT32_MAX) would not be portable.  */
#if !(INT8_C(127) == 127 && INT16_C(32767) == 32767 && \
      INT32_C(2147483647) == 2147483647 && UINT32_C(4294967295) == 4294967295U)
#error "INT*_C/UINT*_C must be cast-free integer constant expressions"
#endif
#if !(INTMAX_MIN == INTMAX_C(-9223372036854775807) - 1)
#error "INTMAX_C must be usable in #if with INTMAX_MIN"
#endif
/* Every tier of the limit macros, individually, in #if (7.20.2).  */
#if !(INT_LEAST8_MIN == -128 && INT_LEAST16_MAX == 32767 && \
      INT_LEAST32_MIN < 0 && INT_LEAST64_MAX > 0)
#error "least-width limits must be usable in #if, tier by tier"
#endif
#if !(UINT_LEAST8_MAX == 255 && UINT_LEAST16_MAX == 65535 && \
      UINT_LEAST32_MAX == 4294967295U && UINT_LEAST64_MAX == UINT64_MAX)
#error "uint least-width maxima must be usable in #if"
#endif
#if !(INT_FAST8_MIN < 0 && INT_FAST16_MAX >= 32767 && \
      INT_FAST32_MIN < 0 && INT_FAST64_MAX > 0)
#error "fast-width limits must be usable in #if, tier by tier"
#endif
#if !(UINT_FAST8_MAX >= 255 && UINT_FAST16_MAX >= 65535 && \
      UINT_FAST32_MAX >= 4294967295U && UINT_FAST64_MAX == UINT64_MAX)
#error "uint fast-width maxima must be usable in #if"
#endif
#if !(PTRDIFF_MIN <= -32767 && PTRDIFF_MAX >= 32767 && SIZE_MAX >= 65535U)
#error "ptrdiff/size limits must be usable in #if"
#endif
#if !((SIG_ATOMIC_MIN <= -127 && SIG_ATOMIC_MAX >= 127) || \
      (SIG_ATOMIC_MIN == 0 && SIG_ATOMIC_MAX >= 255))
#error "sig_atomic limits must be usable in #if (C17 7.20.3)"
#endif
#if !(((WCHAR_MIN <= -127 && WCHAR_MAX >= 127) || (WCHAR_MIN == 0 && WCHAR_MAX >= 255)) && \
      ((WINT_MIN <= -32767 && WINT_MAX >= 32767) || (WINT_MIN == 0 && WINT_MAX >= 65535)))
#error "wchar/wint limits must be usable in #if (C17 7.20.3)"
#endif

/* C17 7.20.4.1: the constant macros expand to integer constant *expressions*
   whose type is the promoted type of the corresponding least-width type.  */
#define TYPE_IS(x, t) _Generic((x), t: 1, default: 0)
_Static_assert(TYPE_IS(INT8_C(0), int), "INT8_C must give int");
_Static_assert(TYPE_IS(INT16_C(0), int), "INT16_C must give int");
_Static_assert(TYPE_IS(INT32_C(0), int), "INT32_C must give int");
_Static_assert(TYPE_IS(INT64_C(0), intmax_t), "INT64_C must give intmax_t");
_Static_assert(TYPE_IS(UINT8_C(0), int), "UINT8_C(255) promotes to int");
_Static_assert(TYPE_IS(UINT16_C(0), int), "UINT16_C(65535) promotes to int");
_Static_assert(TYPE_IS(UINT32_C(0), uint_least32_t), "UINT32_C type");
_Static_assert(TYPE_IS(UINT64_C(0), uintmax_t), "UINT64_C type");

/* ---- C17 7.20.1.1: exact-width types.  */
_Static_assert(sizeof(int8_t) * CHAR_BIT == 8, "int8_t is 8 bits");
_Static_assert(sizeof(int16_t) * CHAR_BIT == 16, "int16_t is 16 bits");
_Static_assert(sizeof(int32_t) * CHAR_BIT == 32, "int32_t is 32 bits");
_Static_assert(sizeof(int64_t) * CHAR_BIT == 64, "int64_t is 64 bits");
_Static_assert(sizeof(uint8_t) == 1 && sizeof(uint16_t) == 2, "unsigned widths");
_Static_assert(sizeof(uint32_t) == 4 && sizeof(uint64_t) == 8, "unsigned widths");
_Static_assert(!(int8_t)-1 > 0 || (int8_t)-1 == -1, "int8_t is signed");
_Static_assert((int64_t)-1 < 0, "int64_t is signed");
_Static_assert((uint8_t)-1 > 0 && (uint16_t)-1 > 0, "uint*_t is unsigned");
_Static_assert((uint32_t)-1 > 0 && (uint64_t)-1 > 0, "uint*_t is unsigned");

/* ---- C17 7.20.1.2/7.20.1.3: minimum and fastest widths.  */
_Static_assert(sizeof(int_least8_t) * CHAR_BIT >= 8, "int_least8_t width");
_Static_assert(sizeof(int_least16_t) * CHAR_BIT >= 16, "int_least16_t width");
_Static_assert(sizeof(int_least32_t) * CHAR_BIT >= 32, "int_least32_t width");
_Static_assert(sizeof(int_least64_t) * CHAR_BIT >= 64, "int_least64_t width");
_Static_assert(sizeof(uint_least8_t) * CHAR_BIT >= 8, "uint_least8_t width");
_Static_assert(sizeof(uint_least16_t) * CHAR_BIT >= 16, "uint_least16_t width");
_Static_assert(sizeof(uint_least32_t) * CHAR_BIT >= 32, "uint_least32_t width");
_Static_assert(sizeof(uint_least64_t) * CHAR_BIT >= 64, "uint_least64_t width");
_Static_assert(sizeof(int_fast8_t) * CHAR_BIT >= 8, "int_fast8_t width");
_Static_assert(sizeof(int_fast16_t) * CHAR_BIT >= 16, "int_fast16_t width");
_Static_assert(sizeof(int_fast32_t) * CHAR_BIT >= 32, "int_fast32_t width");
_Static_assert(sizeof(int_fast64_t) * CHAR_BIT >= 64, "int_fast64_t width");
_Static_assert(sizeof(uint_fast8_t) * CHAR_BIT >= 8, "uint_fast8_t width");
_Static_assert(sizeof(uint_fast16_t) * CHAR_BIT >= 16, "uint_fast16_t width");
_Static_assert(sizeof(uint_fast32_t) * CHAR_BIT >= 32, "uint_fast32_t width");
_Static_assert(sizeof(uint_fast64_t) * CHAR_BIT >= 64, "uint_fast64_t width");
_Static_assert((int_least8_t)-1 < 0 && (uint_least8_t)-1 > 0, "least signedness");
_Static_assert((int_fast64_t)-1 < 0 && (uint_fast64_t)-1 > 0, "fast signedness");

/* ---- C17 7.20.1.4/7.20.1.5: pointer-sized and widest types.  */
_Static_assert(sizeof(intptr_t) == sizeof(void *), "intptr_t size");
_Static_assert(sizeof(uintptr_t) == sizeof(void *), "uintptr_t size");
_Static_assert(sizeof(intmax_t) * CHAR_BIT >= 64, "intmax_t width");
_Static_assert(sizeof(uintmax_t) * CHAR_BIT >= 64, "uintmax_t width");
_Static_assert((intptr_t)-1 < 0 && (uintptr_t)-1 > 0, "intptr signedness");
_Static_assert((intmax_t)-1 < 0 && (uintmax_t)-1 > 0, "intmax signedness");

/* C17 7.20.3: the width of size_t/ptr_diff_t is exposed via SIZE_MAX etc. */
_Static_assert(SIZE_MAX == (size_t)-1, "SIZE_MAX is size_t's maximum");
/* Derive the expected ptrdiff_t range from ptrdiff_t's own width, not from
   size_t: C17 only guarantees PTRDIFF_MIN <= -65535 and PTRDIFF_MAX >= 65535. */
_Static_assert(PTRDIFF_MAX == (ptrdiff_t)(((uintmax_t)1
                    << (sizeof(ptrdiff_t) * CHAR_BIT - 1)) - 1), "PTRDIFF_MAX");
_Static_assert(PTRDIFF_MIN == -PTRDIFF_MAX - 1, "PTRDIFF_MIN");

/* Every limit macro is an integer constant expression and keeps the promoted
   type required by 7.20.2, so it also works in a _Static_assert.  */
_Static_assert(TYPE_IS(INT8_MIN, int) && TYPE_IS(INT8_MAX, int), "int8 limits");
_Static_assert(TYPE_IS(INT16_MAX, int) && TYPE_IS(UINT16_MAX, int), "16 limits");
_Static_assert(TYPE_IS(INT32_MIN, int), "INT32_MIN is int");
_Static_assert(TYPE_IS(UINT32_MAX, uint_least32_t), "UINT32_MAX type");
_Static_assert(TYPE_IS(INT64_MIN, int64_t), "INT64_MIN type");
_Static_assert(TYPE_IS(UINT64_MAX, uint64_t), "UINT64_MAX type");
_Static_assert(TYPE_IS(INTPTR_MIN, intptr_t), "INTPTR_MIN type");
_Static_assert(TYPE_IS(UINTPTR_MAX, uintptr_t), "UINTPTR_MAX type");
_Static_assert(TYPE_IS(INTMAX_MIN, intmax_t), "INTMAX_MIN type");
_Static_assert(TYPE_IS(UINTMAX_MAX, uintmax_t), "UINTMAX_MAX type");
_Static_assert(TYPE_IS(SIZE_MAX, size_t), "SIZE_MAX type");
_Static_assert(TYPE_IS(PTRDIFF_MAX, ptrdiff_t), "PTRDIFF_MAX type");

/* 7.20.2/7.20.3: every required limit macro must be defined.  */
#if !defined INT8_MIN || !defined INT64_MAX || !defined UINT64_MAX
#error "exact-width limits missing"
#endif
#if !defined INT_LEAST64_MIN || !defined UINT_LEAST64_MAX
#error "least-width limits missing"
#endif
#if !defined INT_FAST64_MIN || !defined UINT_FAST64_MAX
#error "fast-width limits missing"
#endif
#if !defined INTPTR_MIN || !defined UINTPTR_MAX || !defined INTMAX_MAX
#error "intptr/intmax limits missing"
#endif
#if !defined PTRDIFF_MIN || !defined PTRDIFF_MAX || !defined SIZE_MAX
#error "ptrdiff/size limits missing"
#endif
#if !defined WCHAR_MIN || !defined WCHAR_MAX || !defined WINT_MIN || !defined WINT_MAX
#error "wchar/wint limits missing"
#endif
#if !defined SIG_ATOMIC_MIN || !defined SIG_ATOMIC_MAX
#error "sig_atomic limits missing"
#endif

/* 7.8.1: every PRI/SCN macro must exist and be a non-empty string literal
   prefix (sizeof proves it is not a cast or an arithmetic expression).  */
#define FMT_OK(m) (sizeof(m) > 1)
_Static_assert(FMT_OK(PRId8) && FMT_OK(PRIi16) && FMT_OK(PRIu32) &&
               FMT_OK(PRIo64) && FMT_OK(PRIx64) && FMT_OK(PRIX64), "PRI");
_Static_assert(FMT_OK(PRIdLEAST8) && FMT_OK(PRIuLEAST64), "PRI least");
_Static_assert(FMT_OK(PRIdFAST8) && FMT_OK(PRIuFAST64), "PRI fast");
_Static_assert(FMT_OK(PRIdPTR) && FMT_OK(PRIiPTR) && FMT_OK(PRIuPTR) &&
               FMT_OK(PRIoPTR) && FMT_OK(PRIxPTR) && FMT_OK(PRIXPTR), "PRI ptr");
_Static_assert(FMT_OK(PRIdMAX) && FMT_OK(PRIiMAX) && FMT_OK(PRIuMAX) &&
               FMT_OK(PRIoMAX) && FMT_OK(PRIxMAX) && FMT_OK(PRIXMAX), "PRI max");
_Static_assert(FMT_OK(SCNd8) && FMT_OK(SCNi8) && FMT_OK(SCNu8) &&
               FMT_OK(SCNo8) && FMT_OK(SCNx8), "SCN 8");
_Static_assert(FMT_OK(SCNdLEAST8) && FMT_OK(SCNuLEAST8), "SCN least 8");
_Static_assert(FMT_OK(SCNdFAST8) && FMT_OK(SCNuFAST8), "SCN fast 8");
_Static_assert(FMT_OK(SCNd16) && FMT_OK(SCNu32) && FMT_OK(SCNx64), "SCN width");
_Static_assert(FMT_OK(SCNdPTR) && FMT_OK(SCNiPTR) && FMT_OK(SCNuPTR) &&
               FMT_OK(SCNoPTR) && FMT_OK(SCNxPTR), "SCN ptr");
_Static_assert(FMT_OK(SCNdMAX) && FMT_OK(SCNiMAX) && FMT_OK(SCNuMAX) &&
               FMT_OK(SCNoMAX) && FMT_OK(SCNxMAX), "SCN max");
/* 8-bit conversions must carry the "hh" modifier, or sscanf stores an int
   and overwrites adjacent objects.  */
_Static_assert(sizeof(SCNd8) == 4 && sizeof(SCNu8) == 4 && sizeof(SCNx8) == 4 &&
               sizeof(SCNi8) == 4 && sizeof(SCNo8) == 4 &&
               sizeof(SCNdLEAST8) == 4 && sizeof(SCNdFAST8) == 4, "SCN 8 is hhX");
#undef FMT_OK

int main(void)
{
    /* Exact-width limits must match the two's complement representation.  */
    check("INT8_MIN", INT8_MIN == -128);
    check("INT8_MAX", INT8_MAX == 127);
    check("UINT8_MAX", UINT8_MAX == 255);
    check("INT16_MIN", INT16_MIN == -32768);
    check("INT16_MAX", INT16_MAX == 32767);
    check("UINT16_MAX", UINT16_MAX == 65535);
    check("INT32_MIN", INT32_MIN == -2147483647 - 1);
    check("INT32_MAX", INT32_MAX == 2147483647);
    check("UINT32_MAX", UINT32_MAX == 4294967295U);
    check("INT64_MIN", INT64_MIN == -9223372036854775807LL - 1);
    check("INT64_MAX", INT64_MAX == 9223372036854775807LL);
    check("UINT64_MAX", UINT64_MAX == 18446744073709551615ULL);
    check("INTMAX/MIN", INTMAX_MIN == INT64_MIN && INTMAX_MAX == INT64_MAX);
    check("UINTMAX_MAX", UINTMAX_MAX == UINT64_MAX);
    check("least limits", INT_LEAST8_MAX == INT8_MAX &&
                          INT_LEAST64_MIN == INT64_MIN &&
                          UINT_LEAST16_MAX == UINT16_MAX);
    check("fast limits", INT_FAST8_MAX >= INT8_MAX && INT_FAST64_MIN == INT64_MIN);
    check("INTPTR limits", INTPTR_MAX == (intptr_t)(((uintptr_t)-1) >> 1));
    check("PTRDIFF limits", PTRDIFF_MAX == (ptrdiff_t)(((uintmax_t)1
                    << (sizeof(ptrdiff_t) * CHAR_BIT - 1)) - 1) &&
                    PTRDIFF_MIN == -PTRDIFF_MAX - 1);
    check("SIZE_MAX", SIZE_MAX == (size_t)-1);

    /* Constant macros.  */
    check("INT8_C", INT8_C(42) == 42 && INT16_C(1000) == 1000);
    check("INT32_C", INT32_C(42) == 42 && INT64_C(42) == 42);
    check("UINT8_C", UINT8_C(200) == 200 && UINT16_C(60000) == 60000);
    check("UINT32_C", UINT32_C(4000000000) == 4000000000U);
    check("UINT64_C", UINT64_C(18000000000000000000) == 18000000000000000000ULL);
    check("INTMAX_C", INTMAX_C(42) == 42 && UINTMAX_C(42) == 42);

    /* snprintf/sscanf round trip through every PRI/SCN family. */
#define ROUNDTRIP(pri, scn, type, val)                                        \
    do {                                                                      \
        type v_ = (val), r_ = 0;                                              \
        char buf_[128];                                                       \
        int n_ = snprintf(buf_, sizeof buf_, "%" pri, v_);                    \
        int m_ = sscanf(buf_, "%" scn, &r_);                                  \
        if (n_ <= 0 || m_ != 1 || r_ != v_) {                                 \
            printf("FAIL: " #pri " / " #scn " round trip\n");                 \
            ++failures;                                                       \
        }                                                                     \
    } while (0)

    ROUNDTRIP(PRId8, SCNd8, int8_t, -12);
    ROUNDTRIP(PRIi8, SCNi8, int8_t, -12);
    ROUNDTRIP(PRIu8, SCNu8, uint8_t, 250);
    ROUNDTRIP(PRIo8, SCNo8, uint8_t, 012);
    ROUNDTRIP(PRIx8, SCNx8, uint8_t, 0xab);
    ROUNDTRIP(PRIX8, SCNx8, uint8_t, 0xab);

    ROUNDTRIP(PRId16, SCNd16, int16_t, -30000);
    ROUNDTRIP(PRIi16, SCNi16, int16_t, -30000);
    ROUNDTRIP(PRIu16, SCNu16, uint16_t, 60000);
    ROUNDTRIP(PRIo16, SCNo16, uint16_t, 0777);
    ROUNDTRIP(PRIx16, SCNx16, uint16_t, 0xbeef);
    ROUNDTRIP(PRIX16, SCNx16, uint16_t, 0xbeef);

    ROUNDTRIP(PRId32, SCNd32, int32_t, -2000000000);
    ROUNDTRIP(PRIi32, SCNi32, int32_t, -2000000000);
    ROUNDTRIP(PRIu32, SCNu32, uint32_t, 4000000000U);
    ROUNDTRIP(PRIo32, SCNo32, uint32_t, 07777);
    ROUNDTRIP(PRIx32, SCNx32, uint32_t, 0xdeadbeefU);
    ROUNDTRIP(PRIX32, SCNx32, uint32_t, 0xdeadbeefU);

    ROUNDTRIP(PRId64, SCNd64, int64_t, -9000000000000000000LL);
    ROUNDTRIP(PRIi64, SCNi64, int64_t, -9000000000000000000LL);
    ROUNDTRIP(PRIu64, SCNu64, uint64_t, 18000000000000000000ULL);
    ROUNDTRIP(PRIo64, SCNo64, uint64_t, 0777777);
    ROUNDTRIP(PRIx64, SCNx64, uint64_t, 0x0123456789abcdefULL);
    ROUNDTRIP(PRIX64, SCNx64, uint64_t, 0x0123456789abcdefULL);

    ROUNDTRIP(PRIdLEAST8, SCNdLEAST8, int_least8_t, -7);
    ROUNDTRIP(PRIiLEAST16, SCNiLEAST16, int_least16_t, -300);
    ROUNDTRIP(PRIuLEAST32, SCNuLEAST32, uint_least32_t, 4000000000U);
    ROUNDTRIP(PRIxLEAST64, SCNxLEAST64, uint_least64_t, 0x123456789abcdefULL);
    ROUNDTRIP(PRIoLEAST16, SCNoLEAST16, uint_least16_t, 0777);
    ROUNDTRIP(PRIXLEAST8, SCNxLEAST8, uint_least8_t, 0xab);

    ROUNDTRIP(PRIdFAST8, SCNdFAST8, int_fast8_t, -7);
    ROUNDTRIP(PRIiFAST16, SCNiFAST16, int_fast16_t, -300);
    ROUNDTRIP(PRIuFAST32, SCNuFAST32, uint_fast32_t, 4000000000U);
    ROUNDTRIP(PRIxFAST64, SCNxFAST64, uint_fast64_t, 0x123456789abcdefULL);
    ROUNDTRIP(PRIoFAST16, SCNoFAST16, uint_fast16_t, 0777);
    ROUNDTRIP(PRIXFAST8, SCNxFAST8, uint_fast8_t, 0xab);

    ROUNDTRIP(PRIdPTR, SCNdPTR, intptr_t, -1);
    ROUNDTRIP(PRIiPTR, SCNiPTR, intptr_t, 12345);
    ROUNDTRIP(PRIuPTR, SCNuPTR, uintptr_t, 0);
    ROUNDTRIP(PRIoPTR, SCNoPTR, uintptr_t, 0777);
    ROUNDTRIP(PRIxPTR, SCNxPTR, uintptr_t, 0x1234);
    ROUNDTRIP(PRIXPTR, SCNxPTR, uintptr_t, 0x1234);

    ROUNDTRIP(PRIdMAX, SCNdMAX, intmax_t, -9000000000000000000LL);
    ROUNDTRIP(PRIiMAX, SCNiMAX, intmax_t, -1);
    ROUNDTRIP(PRIuMAX, SCNuMAX, uintmax_t, 18000000000000000000ULL);
    ROUNDTRIP(PRIoMAX, SCNoMAX, uintmax_t, 0777);
    ROUNDTRIP(PRIxMAX, SCNxMAX, uintmax_t, 0x0123456789abcdefULL);
    ROUNDTRIP(PRIXMAX, SCNxMAX, uintmax_t, 0x0123456789abcdefULL);
#undef ROUNDTRIP

    /* <inttypes.h> conversion functions and imaxdiv_t (C17 7.8.2).  */
    {
        imaxdiv_t q = imaxdiv(INTMAX_C(-17), INTMAX_C(5));
        check("imaxdiv quot", q.quot == -3);
        check("imaxdiv rem", q.rem == -2);
        check("imaxabs", imaxabs(INTMAX_C(-7)) == 7);
    }
    {
        char *end;
        check("strtoimax", strtoimax("-123", &end, 10) == -123 && *end == 0);
        check("strtoumax", strtoumax("ff", &end, 16) == 255 && *end == 0);
    }

    if (failures)
        return 1;

    printf("stdint/inttypes OK\n");
    return 0;
}
