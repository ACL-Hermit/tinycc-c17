struct S { char tag; double data[]; };
struct S2 { double x; char tag; char data[]; };
struct S3 { int n; char fam[]; };
typedef struct { long double x; char f[]; } S4;
int a[(sizeof(struct S)==8) ? 1 : -1];
int b[(sizeof(struct S2)==16) ? 1 : -1];
int c[(sizeof(struct S3)==4) ? 1 : -1];
int main(void){ return (int)(sizeof(struct S)+sizeof(struct S2)+sizeof(struct S3)+sizeof(S4)); }
