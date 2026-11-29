#include <stdio.h>

/* C17 6.10.3: variadic macros, empty __VA_ARGS__, # and ## interplay */

#define STR(x) #x
#define XSTR(x) STR(x)
#define CNT(...) CNT_(__VA_ARGS__, 5, 4, 3, 2, 1, 0)
#define CNT_(a, b, c, d, e, n, ...) n
#define FIRST(a, ...) a
#define APPLY(f, ...) f(__VA_ARGS__)
#define ADD(a, b) ((a) + (b))

/* comma-swallowing GNU extension: only valid when the variadic part is empty */
#define GLOG(fmt, ...) printf(fmt, ##__VA_ARGS__)

/* stringify the whole argument list, commas included */
#define ARGS(...) #__VA_ARGS__

/* token pasting with a parameter next to ## */
#define CAT(a, b) a##b
#define CAT3(a, b, c) a##b##c
#define XCAT(a, b) CAT(a, b)

/* variadic part used more than once */
#define TWICE(...) (ADD(__VA_ARGS__) + ADD(__VA_ARGS__))

int main(void)
{
    int CAT(foo, 1) = 4;            /* paste in a declaration */
    int CAT3(a, b, c) = 7;

    printf("%d\n", CNT());
    printf("%d\n", CNT(1));
    printf("%d\n", CNT(1, 2));
    printf("%d\n", CNT(1, 2, 3));

    printf("%d\n", FIRST(10, 20, 30));
    printf("%d\n", APPLY(ADD, 2, 3));
    printf("%d\n", TWICE(4, 5));

    printf("%d %d\n", foo1, abc);

    printf("[%s]\n", ARGS());
    printf("[%s]\n", ARGS(1, 2, 3));
    printf("[%s]\n", ARGS( a , b , c ));
    printf("[%s]\n", ARGS(add(1, 2)));
    printf("[%s]\n", STR( a  +   b ));

    GLOG("plain\n");
    GLOG("%d%s\n", 42, "x");

    /* variadic macro whose args contain commas inside parens */
    printf("%d\n", ADD((1, 2), 3));

    return 0;
}
