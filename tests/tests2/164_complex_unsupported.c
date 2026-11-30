/* C17 6.10.8.3 / 7.3: TinyCC does not implement _Complex, so it must
   define __STDC_NO_COMPLEX__ and diagnose <complex.h>, _Complex and
   _Imaginary instead of failing with a confusing error.  It must also
   *not* claim IEC 60559 complex arithmetic (6.10.8.3p3) and must not
   provide the CMPLX/CMPLXF/CMPLXL macros of 7.3.9.1.  */

#if defined ERR_COMPLEX
double _Complex z;
#elif defined ERR_IMAGINARY
float _Imaginary w;
#elif defined ERR_HEADER
#include <complex.h>
#else
#include <stdio.h>

#ifdef __STDC_NO_COMPLEX__
# define HAVE_NO_COMPLEX 1
#else
# define HAVE_NO_COMPLEX 0
#endif

#ifdef __STDC_IEC_559_COMPLEX__
# define HAVE_IEC_559_COMPLEX 1
#else
# define HAVE_IEC_559_COMPLEX 0
#endif

/* 7.3.9.1: CMPLX, CMPLXF, CMPLXL live in <complex.h>; without it they
   must not be visible as macros or identifiers.  */
#if defined CMPLX || defined CMPLXF || defined CMPLXL
# define HAVE_CMPLX 1
#else
# define HAVE_CMPLX 0
#endif

int main(void)
{
    printf("defined=%d\n", HAVE_NO_COMPLEX);
    printf("iec559_complex=%d\n", HAVE_IEC_559_COMPLEX);
    printf("cmplx=%d\n", HAVE_CMPLX);
#if defined __STDC_VERSION__ && __STDC_VERSION__ >= 201112L
    /* C11/C17 6.10.8.3: the macro must be present and expand to 1.  */
# ifndef __STDC_NO_COMPLEX__
#  error "__STDC_NO_COMPLEX__ must be defined in C11/C17"
# endif
# if __STDC_NO_COMPLEX__ != 1
#  error "__STDC_NO_COMPLEX__ must expand to 1"
# endif
    /* We do not support the optional IEC 60559 complex types.  */
# ifdef __STDC_IEC_559_COMPLEX__
#  error "__STDC_IEC_559_COMPLEX__ must not be defined"
# endif
#else
    /* Before C11 the macro does not exist (it was added by C11).  */
# ifdef __STDC_NO_COMPLEX__
#  error "__STDC_NO_COMPLEX__ must not be defined before C11"
# endif
#endif
    if (HAVE_IEC_559_COMPLEX)
        return 2;
    if (HAVE_CMPLX)
        return 3;
    return 0;
}
#endif
