#ifndef _STDDEF_H
#define _STDDEF_H

typedef __SIZE_TYPE__ size_t;
#ifndef __STRICT_ANSI__
typedef __PTRDIFF_TYPE__ ssize_t;
#endif
typedef __WCHAR_TYPE__ wchar_t;
typedef __PTRDIFF_TYPE__ ptrdiff_t;
#ifndef __STRICT_ANSI__
typedef __PTRDIFF_TYPE__ intptr_t;
typedef __SIZE_TYPE__ uintptr_t;
#endif

/* Guard with defined() as well: in a C89/C90 translation unit
   __STDC_VERSION__ is not defined, and a bare use in #if is undefined
   behaviour (and -Wundef diagnostics).  */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
/* C11 7.19p2: max_align_t is an object type whose alignment is as great
   as that of any other scalar type.  Use a struct (as GCC/glibc do) so
   that sizeof() and _Alignof() follow the target ABI; a union of just
   long long and long double would give the ABI alignment but not the
   ABI size.  The explicit __aligned__(__alignof__(...)) attributes
   guarantee that each member is aligned as strictly as its scalar type
   standalone, even on ABIs where an unaugmented struct member is less
   strictly aligned (e.g. 4 for long long on i386).  */
#ifndef _GCC_MAX_ALIGN_T
#define _GCC_MAX_ALIGN_T
typedef struct {
  long long __max_align_ll __attribute__((__aligned__(__alignof__(long long))));
  long double __max_align_ld __attribute__((__aligned__(__alignof__(long double))));
} max_align_t;
#endif
#endif

#ifndef NULL
#define NULL ((void*)0)
#endif

#undef offsetof
#define offsetof(type, field) __builtin_offsetof(type, field)

#ifndef __STRICT_ANSI__
void *alloca(size_t size);
#endif

#endif

/* Older glibc require a wint_t from <stddef.h> (when requested
   by __need_wint_t, as otherwise stddef.h isn't allowed to
   define this type).   Note that this must be outside the normal
   _STDDEF_H guard, so that it works even when we've included the file
   already (without requiring wint_t).  Some other libs define _WINT_T
   if they've already provided that type, so we can use that as guard.
   TCC defines __WINT_TYPE__ for us.  */
#if defined (__need_wint_t)
#ifndef _WINT_T
#define _WINT_T
typedef __WINT_TYPE__ wint_t;
#endif
#undef __need_wint_t
#endif
