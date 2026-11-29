int main(void){ int **pp=0; int *restrict *rpp = pp; int **q = rpp; (void)q; return 0; }
