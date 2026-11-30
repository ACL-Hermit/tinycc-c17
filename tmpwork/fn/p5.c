#include <stdio.h>
static const char *f(void){ const char *a = __func__; { const char *b = __func__; if (a!=b) puts("DIFF-ADDR"); } return a; }
int main(void){ puts(f()); printf("%s\n", "pre" __func__); return 0; }
