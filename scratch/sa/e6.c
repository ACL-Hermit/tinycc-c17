_Static_assert(1, "a" "b" "c");
_Static_assert(sizeof(struct { int x; }) == sizeof(int), "anon");
int main(void){return 0;}
