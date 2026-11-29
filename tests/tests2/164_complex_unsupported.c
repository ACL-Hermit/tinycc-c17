/* C17 6.10.8.3 / 7.3: TinyCC does not implement _Complex, so it must
   define __STDC_NO_COMPLEX__ and diagnose <complex.h>, _Complex and
   _Imaginary instead of failing with a confusing error.  */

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

int main(void)
{
    printf("defined=%d\n", HAVE_NO_COMPLEX);
#if defined __STDC_NO_COMPLEX__
    printf("value=%d\n", __STDC_NO_COMPLEX__);
# if __STDC_NO_COMPLEX__ != 1
#  error "__STDC_NO_COMPLEX__ must expand to 1"
# endif
#endif
    return 0;
}
#endif
