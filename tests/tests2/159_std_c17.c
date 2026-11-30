/* Check that -std= selects the C standard, defines
   __STDC_VERSION__ accordingly: 201710L for c17/gnu17 and its aliases
   (c18, gnu18, iso9899:2017, iso9899:2018), 201112L for c11/gnu11 and
   iso9899:2011, 199901L for the default, c99/gnu99 and iso9899:1999.
   ISO spellings select strict mode (no GNU extensions), gnu spellings
   keep them; the Makefile also compiles a GNU-only construct in each.
   The Makefile compiles this file once per spelling, passing the
   expected value in EXPECT and the spelling in MODE. */
#include <stdio.h>

#ifndef EXPECT
# error EXPECT must be defined by the Makefile
#endif
#ifndef MODE
# error MODE must be defined by the Makefile
#endif
#ifndef STRICT
# error STRICT must be defined by the Makefile
#endif

#if __STDC_VERSION__ != EXPECT
# error unexpected __STDC_VERSION__
#endif

/* ISO spellings select strict ISO mode and define __STRICT_ANSI__
   (6.10.8.1); the gnu spellings and the default keep GNU extensions
   and must not define it. */
#if STRICT
# ifndef __STRICT_ANSI__
#  error __STRICT_ANSI__ must be defined in strict ISO mode
# endif
#else
# ifdef __STRICT_ANSI__
#  error __STRICT_ANSI__ must not be defined with GNU extensions
# endif
#endif

/* ISO/IEC 9899:2018 6.10.8.1: __STDC_VERSION__ is a long integer
   constant, not a plain int one.  _Generic is only usable in the C
   translation phases, not in #if expressions. */
typedef char stdc_version_is_long[
    _Generic(__STDC_VERSION__, long: 1, default: -1)];

/* C11 and later provide _Static_assert and anonymous struct/union
   members. */
#if EXPECT >= 201112L
_Static_assert(1, "C11 and later support _Static_assert");
#endif

#define S2(x) #x
#define S(x) S2(x)

int main(void)
{
    printf("%s: __STDC_VERSION__ = %sL\n", S(MODE), S(EXPECT));
    return 0;
}
