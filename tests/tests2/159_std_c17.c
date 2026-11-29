/* Check that -std=c17 / -std=gnu17 select C17, i.e. define
   __STDC_VERSION__ as 201710L, while -std=c11 / -std=gnu11 keep
   defining 201112L.  The Makefile compiles this file once per spelling,
   passing the expected value in EXPECT and the spelling in MODE. */
#include <stdio.h>

#if !defined(EXPECT) || !defined(MODE)
# error EXPECT and MODE must be defined by the Makefile
#endif

#if __STDC_VERSION__ != EXPECT
# error unexpected __STDC_VERSION__
#endif

#define S2(x) #x
#define S(x) S2(x)

int main(void)
{
    printf("%s: __STDC_VERSION__ = %sL\n", S(MODE), S(EXPECT));
    return 0;
}
