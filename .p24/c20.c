struct S{int a,b;}; int a[sizeof(struct S)]; int main(void){return sizeof a;}
