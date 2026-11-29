#include <stdio.h>

#define G(...) <__VA_ARGS__>
#define F(a, ...) a
#define ARGS(...) #__VA_ARGS__
#define CAT(a, b) a##b
#define LPASTE(...) CAT(x, __VA_ARGS__)
#define RPASTE(...) CAT(__VA_ARGS__, y)
#define EXPL(...) G(__VA_ARGS__)
#define CALL(m, ...) m(__VA_ARGS__)
#define ADD(a,b) ((a)+(b))

int CAT(ab,1);
int CAT(ab,1) = 3;

int main(void)
{
    printf("[%s]\n", ARGS());
    printf("[%s]\n", ARGS(1, 2));
    printf("[%s]\n", ARGS( a ,  b ));
    printf("[%s]\n", ARGS((1, 2), 3));
    printf("[%s]\n", ARGS("a\"b", 'c'));
    printf("[%d]\n", F(1));
    printf("[%d]\n", F(1, 2, 3));
    printf("%d\n", CALL(ADD, 4, 5));
    printf("%d\n", CAT(ab,1));
    return 0;
}
