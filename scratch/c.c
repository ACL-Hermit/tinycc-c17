int main(void){ int *restrict **p1 = 0; int ***p2 = p1; (void)p2; return 0; }
