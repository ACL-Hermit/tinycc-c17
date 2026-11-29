_Static_assert(-1, "neg");
_Static_assert((unsigned)-1, "u");
_Static_assert(1 ? 1 : 0, "ternary");
_Static_assert((int)0 == 0, "cast");
int main(void){return 0;}
