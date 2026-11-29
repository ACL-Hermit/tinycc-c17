/* Test <stddef.h> max_align_t and <stdbool.h> (C17 7.19, 7.18).
   stddef.h: max_align_t must be an object type whose alignment is at
   least as strict as that of every scalar type, and its size must be a
   multiple of its alignment (so arrays of it stay aligned).
   stdbool.h: bool/true/false plus __bool_true_false_are_defined.

   The Makefile rule below drives three modes:
     -std=c17                 full test
     -std=c11                 full test
     -std=c99 -DONLY_STDBOOL  <stdbool.h> and the C99 part of <stddef.h>
     -std=c99 -DCHECK_C99_MAX_ALIGN  must FAIL to compile (7.19p2)
*/

/* Mode 1: compile-only probe.  max_align_t is a C11 addition, so this
   translation unit must not compile under -std=c99.  */
#ifdef CHECK_C99_MAX_ALIGN
#include <stddef.h>
max_align_t c99_max_align_object;
#else /* !CHECK_C99_MAX_ALIGN */

/* <stdbool.h> is C99, so the whole boolean part also runs under -std=c99;
   max_align_t needs C11 and is skipped in that mode.  */
#ifdef ONLY_STDBOOL
#define TEST_NAME "stdbool"
#else
#define TEST_NAME "stddef/stdbool"
#endif

#ifndef ONLY_STDBOOL
#if __STDC_VERSION__ < 201112L
#error "this test needs -std=c11 or -std=c17"
#endif
#endif
#ifdef EXPECT_STDC
#if __STDC_VERSION__ != EXPECT_STDC
#error "__STDC_VERSION__ does not match the selected -std="
#endif
#endif

#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#ifndef ONLY_STDBOOL
#include <stdint.h>
#endif

static int failures;

static void check(const char *what, int cond)
{
    if (!cond) {
        printf("FAIL: %s\n", what);
        ++failures;
    }
}

/* ---- C17 7.18p2/p3: true and false are the constants 1 and 0 and are
   usable in preprocessor conditionals.  */
#if !true
#error "true must be nonzero in #if"
#endif
#if false
#error "false must be zero in #if"
#endif
#if !__bool_true_false_are_defined
#error "__bool_true_false_are_defined must be nonzero in #if"
#endif
#if __bool_true_false_are_defined != 1
#error "__bool_true_false_are_defined must expand to 1"
#endif

/* 7.18p4: bool, true and false are macros, not keywords/enums, and an
   implementation is allowed to #undef and redefine them.  */
#ifndef bool
#error "bool must be a macro"
#endif
#ifndef true
#error "true must be a macro"
#endif
#ifndef false
#error "false must be a macro"
#endif
#undef bool
#undef true
#undef false
#define bool _Bool
#define true 1
#define false 0
_Static_assert(true == 1 && false == 0, "redefinable per 7.18p4");

_Static_assert(true == 1, "true is 1");
_Static_assert(false == 0, "false is 0");
_Static_assert(sizeof(bool) == 1, "sizeof(bool) == 1");
_Static_assert((bool)0 == 0 && (bool)1 == 1, "bool conversions");
_Static_assert((bool)0.5 == 1, "any nonzero value converts to 1");
_Static_assert((bool)2 == 1 && (bool)-1 == 1, "integer to bool is 0/1");
_Static_assert(sizeof(true + true) == sizeof(int), "bool promotes to int");
/* 7.18p3: true and false have type int, not _Bool.  */
_Static_assert(_Generic(true, int: 1, default: 0), "true has type int");
_Static_assert(_Generic(false, int: 1, default: 0), "false has type int");
_Static_assert(_Generic((bool)1, _Bool: 1, default: 0), "bool is _Bool");

/* ---- C17 7.19p3: max_align_t alignment is as strict as any scalar.  */
#ifndef ONLY_STDBOOL

enum align_probe { ALIGN_PROBE };

_Static_assert(_Alignof(max_align_t) >= _Alignof(_Bool), "align _Bool");
_Static_assert(_Alignof(max_align_t) >= _Alignof(char), "align char");
_Static_assert(_Alignof(max_align_t) >= _Alignof(short), "align short");
_Static_assert(_Alignof(max_align_t) >= _Alignof(int), "align int");
_Static_assert(_Alignof(max_align_t) >= _Alignof(long), "align long");
_Static_assert(_Alignof(max_align_t) >= _Alignof(long long), "align long long");
_Static_assert(_Alignof(max_align_t) >= _Alignof(float), "align float");
_Static_assert(_Alignof(max_align_t) >= _Alignof(double), "align double");
_Static_assert(_Alignof(max_align_t) >= _Alignof(long double), "align long double");
_Static_assert(_Alignof(max_align_t) >= _Alignof(enum align_probe), "align enum");
_Static_assert(_Alignof(max_align_t) >= _Alignof(void *), "align void *");
_Static_assert(_Alignof(max_align_t) >= _Alignof(char *), "align char *");
_Static_assert(_Alignof(max_align_t) >= _Alignof(int (*)(void)), "align fn ptr");
_Static_assert(_Alignof(max_align_t) >= _Alignof(size_t), "align size_t");
_Static_assert(_Alignof(max_align_t) >= _Alignof(ptrdiff_t), "align ptrdiff_t");
_Static_assert(_Alignof(max_align_t) >= _Alignof(wchar_t), "align wchar_t");
_Static_assert(_Alignof(max_align_t) >= _Alignof(intmax_t), "align intmax_t");
/* An alignment is always a power of two.  */
_Static_assert((_Alignof(max_align_t) & (_Alignof(max_align_t) - 1)) == 0,
               "alignof max_align_t is a power of two");
_Static_assert(sizeof(max_align_t) >= sizeof(long double), "sizeof long double");
_Static_assert(sizeof(max_align_t) >= sizeof(long long), "sizeof long long");
_Static_assert(sizeof(max_align_t) % _Alignof(max_align_t) == 0,
               "sizeof is a multiple of _Alignof");

/* A max_align_t member must give a struct the full alignment.  */
struct with_max_align {
    char c;
    max_align_t m;
};
_Static_assert(_Alignof(struct with_max_align) >= _Alignof(long double),
               "struct with max_align_t member");

/* max_align_t is an object type, usable for arrays, pointers and objects.  */
_Static_assert(sizeof(max_align_t[4]) == 4 * sizeof(max_align_t),
               "array of max_align_t");
_Static_assert(sizeof(max_align_t *) == sizeof(void *), "pointer to max_align_t");

/* offsetof and NULL come from <stddef.h> as well.  */
_Static_assert(offsetof(struct with_max_align, m) > 0, "offsetof works");
/* 7.19p3: ptrdiff_t is the signed integer type, size_t the unsigned one.  */
_Static_assert((ptrdiff_t)-1 < 0, "ptrdiff_t is signed");
_Static_assert((size_t)-1 > 0, "size_t is unsigned");
#ifndef NULL
#error "NULL must be defined by <stddef.h>"
#endif

/* offsetof yields a size_t integer constant expression, has type size_t,
   may be used in array bounds and accepts nested member designators.  */
struct offset_sub { char c; int arr[4]; };
struct offset_outer { char c; struct offset_sub sub; };

_Static_assert(_Generic(offsetof(struct offset_outer, sub.arr[0]),
                        size_t: 1, default: 0),
               "offsetof has type size_t");
_Static_assert(offsetof(struct offset_outer, sub.arr[2])
               == offsetof(struct offset_outer, sub)
                  + offsetof(struct offset_sub, arr)
                  + 2 * sizeof(int),
               "nested offsetof designator");
static int offsetof_bound[offsetof(struct offset_outer, sub.arr[2]) + 1];
_Static_assert(sizeof(offsetof_bound)
               == (offsetof(struct offset_outer, sub.arr[2]) + 1) * sizeof(int),
               "offsetof is an integer constant expression");

/* _Alignas(max_align_t) is valid on an object declaration at file scope.  */
_Alignas(max_align_t) static char file_scope_aligned[2 * sizeof(max_align_t)];

/* Storage aligned to max_align_t can hold any scalar: exercise it.  */
union any_scalar {
    long double ld;
    long long ll;
    double d;
    void *p;
    max_align_t m;
};

#endif /* !ONLY_STDBOOL */

static int aligned_for(const void *p, size_t a)
{
    return ((size_t)(const char *)p % a) == 0;
}

int main(void)
{
    bool b;

    /* Runtime conversions follow 6.3.1.2: 0 becomes false, anything
       else becomes true.  */
    b = 0;
    check("bool 0 is false", b == false && !b);
    b = 42;
    check("bool 42 is true", b == true && b == 1);
    b = -1;
    check("bool -1 is true", b == 1);
    b = 0.0;
    check("bool 0.0 is false", !b);
    b = 0.25;
    check("bool 0.25 is true", b == 1);
    b = (void *)0;
    check("bool null pointer is false", !b);
    b = 0;
    check("bool increments to 1", (bool)(b + 1) == 1);

    /* 6.3.1.2: conversion to _Bool stores exactly 0 or 1, so the byte
       representation of a bool object written by a conversion is 0/1.  */
    {
        volatile int seven = 7;
        unsigned char raw = 0xaa;
        b = seven;
        memcpy(&raw, &b, 1);
        check("bool stores byte 1 for true", raw == 1);
        b = 0;
        raw = 0xaa;
        memcpy(&raw, &b, 1);
        check("bool stores byte 0 for false", raw == 0);
    }

#ifndef ONLY_STDBOOL
    /* _Alignas(max_align_t) and max_align_t-typed objects are correctly
       aligned at run time.  */
    {
        _Alignas(max_align_t) char buf[2 * sizeof(max_align_t)];
        max_align_t obj;
        max_align_t *p = (max_align_t *)buf;
        union any_scalar *u = (union any_scalar *)buf;
        check("_Alignas(max_align_t) storage aligned",
              aligned_for(p, _Alignof(max_align_t)));
        check("file-scope _Alignas(max_align_t) storage aligned",
              aligned_for(file_scope_aligned, _Alignof(max_align_t)));
        check("max_align_t object aligned",
              aligned_for(&obj, _Alignof(max_align_t)));
        check("alignof(max_align_t) covers long double",
              _Alignof(max_align_t) >= _Alignof(long double));
        check("union of scalars fits in max_align_t storage",
              sizeof(union any_scalar) <= sizeof(buf));
        u->ld = 1.5L;
        check("long double round trip", u->ld == 1.5L);
        u->ll = -1LL;
        check("long long round trip", u->ll == -1LL);
        u->p = buf;
        check("pointer round trip", u->p == buf);
        check("array step keeps alignment",
              aligned_for(p + 1, _Alignof(max_align_t)));
    }
#endif

    if (failures)
        return 1;

    printf("%s OK (__STDC_VERSION__ %ldL)\n", TEST_NAME,
           (long)__STDC_VERSION__);
    return 0;
}

#endif /* !CHECK_C99_MAX_ALIGN */
