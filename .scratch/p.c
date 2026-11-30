#include <stdio.h>
int main(void)
{
    char s[4] = "abc"; const char cs[4] = "abc"; int a2[2][3];
    int fn(double);
    printf("%d %d %d %d\n",
      _Generic(s, char*:1, default:9),
      _Generic(cs, const char*:2, char*:8, default:9),
      _Generic("abc", char*:3, default:9),
      _Generic(a2, int (*)[3]:4, default:9));
    printf("%d %d\n", _Generic(fn, int (*)(double):5, default:9),
      _Generic((const volatile int)0, int:6, default:9));
    { int i = 0; printf("%d %d\n", _Generic(i++, int:7, default:9), i); }
    { const int c = 1; printf("%d %d\n", _Generic(c, int:1, const int:2, default:9), c); }
    printf("%d\n", _Generic(1, default:10, int:11));
    printf("%d\n", _Generic(1, int:11, default:10));
    return 0;
}
