/* ISO C: 7.3 Complex arithmetic <complex.h>
 *
 * TinyCC does not implement the _Complex type specifier, and therefore
 * defines __STDC_NO_COMPLEX__ (C11/C17 6.10.8.3) for C11 and later.
 *
 * Why this header exists at all (tradeoff):
 *
 *   TCC searches its own include/ directory before the system include
 *   directories, so this file shadows the host <complex.h> (glibc,
 *   musl, ...).  That header uses _Complex, __builtin_complex and the
 *   CMPLX/CMPLXF/CMPLXL macros (7.3.9.1) unconditionally; letting it
 *   through would produce a cascade of confusing errors from <complex.h>,
 *   <math.h> and the compiler builtins TCC does not have.  Shadowing it
 *   turns "every program that includes <complex.h>" into one clear,
 *   deterministic diagnostic, at the price that <complex.h> can never be
 *   used, not even for the (<complex.h>-independent) declarations a
 *   hosted implementation would provide.  Conforming C11/C17 code is
 *   required to test __STDC_NO_COMPLEX__ before including <complex.h>:
 *
 *       #ifndef __STDC_NO_COMPLEX__
 *       # include <complex.h>
 *       #endif
 *
 *   Such code compiles cleanly; see tests/tests2/164_complex_unsupported.c.
 *   Note that __STDC_NO_COMPLEX__ is only defined from C11 on, so in C89
 *   and C99 modes this header simply reports the unsupported type.
 */
#ifndef _COMPLEX_H
#define _COMPLEX_H

#if defined __STDC_NO_COMPLEX__
#error "<complex.h> is not supported: _Complex is not implemented (__STDC_NO_COMPLEX__ is defined)"
#else
#error "<complex.h> is not supported: _Complex is not implemented"
#endif

#endif /* _COMPLEX_H */
