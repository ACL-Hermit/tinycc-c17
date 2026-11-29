int f(void);
int a1[(1,2)];      /* gcc: error? (comma op not constant) */
int a2[1/0];
enum { X = f() };
int main(void){ int b[1.0?1:0]; switch(1){case f():; case (1,2):;} return 0; }
