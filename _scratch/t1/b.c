extern inline int fn(void){ return 42; }
int call(void);
int main(void){ return call()!=42; }
