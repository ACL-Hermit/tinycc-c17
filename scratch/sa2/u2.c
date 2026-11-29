int main(void){ static int x; _Static_assert(x, "noconst"); return 0; }
