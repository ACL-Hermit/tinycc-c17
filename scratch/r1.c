typedef int *ip_t;
restrict ip_t p;
ip_t restrict q;
int main(void){ int **pp=0; int *restrict *rpp = pp; int ***x; int *restrict **p1; int ***p2 = p1; int **q2 = rpp; (void)x;(void)p2;(void)q2; return 0;}
