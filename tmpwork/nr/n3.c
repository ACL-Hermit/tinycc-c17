#include <stdnoreturn.h>
noreturn void g(void);
void g(void) { for(;;); }
int main(void){ g(); }
