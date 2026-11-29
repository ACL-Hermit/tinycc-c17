#include <stdio.h>

#define STR(x) #x
#define XSTR(x) STR(x)
#define V(...) count(__VA_ARGS__)
#define ARGS(...) #__VA_ARGS__

/* pure variadic */
#define V0(...) (0 __VA_ARGS__)
#define WRAP(...) f(__VA_ARGS__)
void f(int a) { printf("f(%d)\n", a); }

/* pasting */
#define JOINL(pfx, ...) pfx ## __VA_ARGS__
#define JOINR(...) __VA_ARGS__ ## _SFX
#define JOINB(pfx, ...) pfx ## __VA_ARGS__ ## _SFX
#define COMMA(fmt, ...) g(fmt, ##__VA_ARGS__)
void g(const char *f, ...) { printf("g(%s)\n", f); }

int PFX_1 = 11;
int v_SFX = 22;
int PFX_1_SFX = 33;

#define OUTER(...) INNER(__VA_ARGS__)
#define INNER(a, b) ((a) * 10 + (b))
#define PASTE(a, b) a ## b

int main(void)
{
    /* 1. whitespace normalization in stringification */
    printf("1:[%s]\n", ARGS(a,   b));
    printf("2:[%s]\n", ARGS(  a  ,  b  ));
    printf("3:[%s]\n", ARGS());
    printf("4:[%s]\n", ARGS(,));
    printf("5:[%s]\n", ARGS(a, , c));
    printf("6:[%s]\n", ARGS("q\n\\z", b));

    /* 2. pasting with empty __VA_ARGS__ */
    printf("7:[%s]\n", ARGS(JOINL(PFX_)));
    printf("8:[%s]\n", ARGS(JOINR()));
    printf("9:[%s]\n", ARGS(JOINB(PFX_)));
    printf("10:%d %d %d\n", PFX_1, v_SFX, PFX_1_SFX);

    /* 3. pasting with 1 token */
    printf("11:[%s]\n", ARGS(JOINL(PFX_, 1)));
    printf("12:[%s]\n", ARGS(JOINR(v)));
    printf("13:[%s]\n", ARGS(JOINB(PFX_, 1)));

    /* 4. pasting with multiple tokens / commas */
    printf("14:[%s]\n", ARGS(JOINL(PFX_, 1, 2)));
    printf("15:[%s]\n", ARGS(JOINR(1, 2)));
    printf("16:[%s]\n", ARGS(JOINB(PFX_, 1, 2)));

    /* 5. gnu comma deletion */
    COMMA("a");
    COMMA("b", 1);
    COMMA("c", 1, 2);

    /* 6. stringify of __VA_ARGS__ w/ inner strings */
    printf("17:[%s]\n", XSTR(ARGS("x", '\'')));

    /* 7. forwarding */
    printf("18:%d\n", OUTER(3, 4));

    return 0;
}
