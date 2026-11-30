#include <stdnoreturn.h>\nnoreturn void g(void);\nvoid g(void){for(;;);}\nint main(void){g();}
