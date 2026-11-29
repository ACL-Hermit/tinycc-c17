void f(int n){ int a[n]; _Static_assert(sizeof a == 4, "vla"); }
int main(void){return 0;}
