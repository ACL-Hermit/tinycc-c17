int printf(const char*, ...);
#define T(e) printf("%-28s : %s\n", #e, _Generic((e), _Bool: "_Bool", int:"int", unsigned:"unsigned", long:"long", unsigned long:"ulong", long long:"llong", unsigned long long:"ullong", default:"?"))
struct S { _Bool b:1; _Bool c:1; unsigned u:3; unsigned u32:32; int i:3; int i31:31; long long ll:33; signed char sc:4; };
int main(void){
    struct S s = {0};
    T(s.b); T(s.u); T(s.u32); T(s.i); T(s.i31); T(s.ll); T(s.sc);
    T(s.b + 1); T(s.u + 1); T(s.i + 1); T(s.ll + 1); T(s.sc + 1);
    T(+s.b); T(-s.b); T(~s.b); T(!s.b);
    T(+s.u); T(~s.u); T(~s.u32);
    T(s.b << 1); T(s.u << 1);
    T(1 ? s.b : 0); T(1 ? s.u : 0); T(1 ? s.i : 0);
    T(s.b == 1);
    printf("sizeof s=%d\n", (int)sizeof(struct S));
    s.c = 2; printf("c=%d\n", s.c);
    s.sc = -8; printf("sc=%d\n", s.sc);
    printf("-s.i=%d s.i=%d\n", -s.i, s.i);
    return 0;
}
