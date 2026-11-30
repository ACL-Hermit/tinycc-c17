static int helper(void){return 1;}
inline int f(void){ return helper(); }
int main(void){ return f(); }
