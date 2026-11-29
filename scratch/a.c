int copy(char *restrict dst, const char *restrict src);
int copy(char *dst, const char *src) { return 0; }
void g(int *restrict *p);
void g(int **p) {}
int main(void){return 0;}
