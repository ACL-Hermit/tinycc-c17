#include <stdio.h>
union U { struct { int x; int y; }; struct { struct { int z; }; }; };
int main(void){ union U u; u.z = 3; printf("%d %d %d\n", u.x, u.y, u.z); return 0; }
