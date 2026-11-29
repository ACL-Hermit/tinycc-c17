enum { A = (int)3.14 };
int a[(int)3.14];
int main(void){ return A + (int)sizeof a; }
