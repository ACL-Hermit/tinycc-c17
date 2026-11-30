#include <stdio.h>
int main(void)
{
    const char s[4] = "abc";
    printf("%d\n", _Generic(s, char *: 1, const char *: 2, default: 3));
    printf("%d\n", _Generic("abc", char *: 1, const char *: 2, default: 3));
    printf("%d\n", _Generic((const int)1, int: 1, const int: 2, default: 3));
    {
      const int ci = 5;
      printf("%d\n", _Generic(ci, int: 1, const int: 2, default: 3));
    }
    {
      volatile int vi = 5;
      printf("%d\n", _Generic(vi, int: 1, volatile int: 2, default: 3));
    }
    return 0;
}
