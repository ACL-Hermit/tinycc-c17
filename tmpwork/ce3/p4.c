enum { A = 1 << 31 };   /* enum value beyond int in C17 (impl-defined type) */
static char buf[A > 0 ? 1 : -1];
int main(void){ return sizeof buf; }
