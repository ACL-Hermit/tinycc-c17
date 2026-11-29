/* C17 6.7.2.2/6.7.2.3: enumerator lists and trailing commas, the
   compatibility of an enumerated type with its underlying integer type,
   and forward (incomplete) enum declarations.

   Run as a program (default), or with one of the ERR_* macros to check
   that invalid declarations are diagnosed.  */

#include <stdio.h>

#if defined ERR_REDEF
/* a completed enum tag cannot be defined twice in the same scope */
enum A { A0, A1 };
enum A { A0, A1 };
int main(void) { return 0; }

#elif defined ERR_INCOMPLETE
/* sizeof of an enum that never got a definition is an error */
enum Fwd;
int main(void) { return (int)sizeof(enum Fwd); }

#elif defined ERR_EMPTY
/* an enumerator list may not be empty (6.7.2.2p1) */
enum Empty { };
int main(void) { return 0; }

#elif defined ERR_EMPTY_COMMA
/* a lone comma is a trailing comma without an enumerator */
enum Empty { , };
int main(void) { return 0; }

#else /* the runnable part */

/* trailing commas, with and without explicit values */
enum One { ONE_A, };
enum Two { TWO_A, TWO_B, };
enum Three { THREE_A = 7, };
enum Four { FOUR_A = 1, FOUR_B = 4, };
/* implicit values continue after an explicit one, then a trailing comma */
enum Five { FIVE_A = 3, FIVE_B, };

/* underlying types: int, unsigned int and a 64-bit type */
enum Signed { SIGNED_NEG = -1 };
enum Unsigned { UNSIGNED_ZERO, UNSIGNED_BIG };
enum Long64 { LONG64_LL = 0x100000000LL };

typedef enum Unsigned UnsignedAlias;

static int takes_int(int x) { return x; }
static int takes_uint(unsigned int x) { return (int)x; }

/* the enumerated type is compatible with its underlying integer type,
   so these redeclarations are benign */
extern enum Unsigned compat_var;
extern unsigned int compat_var;
enum Unsigned compat_var = UNSIGNED_BIG;

/* a pointer to a forward-declared enum is fine */
enum Fwd;
static enum Fwd *fwd_ptr;

int main(void)
{
    int fail = 0;

    printf("trailing=%d %d %d %d %d\n", ONE_A, TWO_B, THREE_A,
           FOUR_B, FIVE_B);
    fail |= ONE_A != 0 || TWO_B != 1 || THREE_A != 7
         || FOUR_B != 4 || FIVE_B != 4;

    /* sizeof of the enum type equals the size of its underlying type */
    printf("sizeof=%d %d %d %d\n", (int)sizeof(enum Signed),
           (int)sizeof(enum Unsigned), (int)sizeof(enum Long64),
           (int)sizeof(int));
    fail |= sizeof(enum Signed) != sizeof(int);
    fail |= sizeof(enum Unsigned) != sizeof(unsigned int);
    fail |= sizeof(enum Long64) != sizeof(long long);

    /* signedness of the underlying type surfaces in conversions */
    printf("sign=%d %d %d\n", (enum Signed)SIGNED_NEG < 0,
           (enum Unsigned)-1 > 0, (enum Long64)LONG64_LL > 0xffffffffLL);
    fail |= !((enum Signed)SIGNED_NEG < 0);
    fail |= !((enum Unsigned)-1 > 0);
    fail |= !((enum Long64)LONG64_LL > 0xffffffffLL);

    /* an enumerator whose value fits in int has type int even when the
       enum's underlying type is unsigned (6.7.2.2p3); an enum object has
       the enumerated type, which is compatible with the underlying one */
    printf("generic=%d %d %d %d\n",
           _Generic(SIGNED_NEG, int: 1, default: 0),
           _Generic(UNSIGNED_ZERO, int: 1, default: 0),
           _Generic((enum Unsigned)0, unsigned int: 1, int: 2, default: 0),
           _Generic((enum Long64)0, long long: 1, int: 2, default: 0));
    fail |= _Generic(SIGNED_NEG, int: 1, default: 0) != 1;
    fail |= _Generic(UNSIGNED_ZERO, int: 1, default: 0) != 1;
    fail |= _Generic((enum Unsigned)0, unsigned int: 1, int: 2, default: 0) != 1;
    fail |= _Generic((enum Long64)0, long long: 1, int: 2, default: 0) != 1;

    /* implicit conversions: enum to int, int to enum, enum to _Bool */
    {
        enum Unsigned u = UNSIGNED_BIG;
        enum Signed s = -3;
        UnsignedAlias ua = u;
        _Bool b = u;
        _Bool b0 = (enum Signed)0;

        printf("conv=%d %d %d %d %d\n", (int)u, (int)s, (int)ua, b, b0);
        fail |= (int)u != (int)UNSIGNED_BIG || s != -3;
        fail |= (int)ua != (int)u || !b || b0;
        fail |= takes_int((int)u) != (int)UNSIGNED_BIG;
        fail |= takes_uint(u) != (int)UNSIGNED_BIG;
        /* usual arithmetic conversions keep unsignedness */
        fail |= !((u + 0u) > 0u);
        fail |= (int)((enum Signed)-2 / 2) != -1;
    }

    /* compatible with the underlying integer type: no diagnostics */
    compat_var = 123u;
    fail |= (int)compat_var != 123;
    {
        unsigned int *pu = &compat_var;
        fail |= *pu != 123u;
    }

    /* the conditional operator keeps the enumerated type when one arm
       has it and the other is its compatible integer type */
    {
        enum Unsigned cu = 1 ? (enum Unsigned)7 : 8u;
        printf("cond=%d\n", (int)cu);
        fail |= (int)cu != 7;
    }

    fail |= fwd_ptr != 0;

    printf("ok=%d\n", !fail);
    return fail;
}
#endif
