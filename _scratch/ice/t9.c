int main(void){ int a[sizeof(int)+_Alignof(long)]; return sizeof a; }
