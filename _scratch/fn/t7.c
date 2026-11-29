#include <stdio.h>
static inline const char *si(void){ return __func__; }
inline const char *ii(void){ return __func__; }
extern inline const char *ei(void){ return __func__; }
int main(void){ printf("%s %s %s\n", si(), ii(), ei()); return 0; }
