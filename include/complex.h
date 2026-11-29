/* ISO C: 7.3 Complex arithmetic <complex.h>
 *
 * TinyCC does not implement the _Complex type specifier, and therefore
 * defines __STDC_NO_COMPLEX__ (C11/C17 6.10.8.3) for C11 and later.
 *
 * This header exists so that including <complex.h> produces one clear
 * diagnostic here instead of a cascade of confusing errors coming from
 * a host <complex.h> that unconditionally uses _Complex, <math.h> and
 * compiler builtins (__builtin_complex, CMPLX, ...) that we do not have.
 */
#ifndef _COMPLEX_H
#define _COMPLEX_H

#if defined __STDC_NO_COMPLEX__
#error "<complex.h> is not supported: _Complex is not implemented (__STDC_NO_COMPLEX__ is defined)"
#else
#error "<complex.h> is not supported: _Complex is not implemented"
#endif

#endif /* _COMPLEX_H */
