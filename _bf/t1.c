int printf(const char*, ...);
struct B {
    _Bool a:1;
    _Bool b:1;
    _Bool :0;
    _Bool c:1;
    unsigned d:3;
};
int main(void){
    struct B s = {0};
    printf("size=%d\n", (int)sizeof(struct B));
    s.a = 2; printf("a=%d\n", s.a);
    s.b = -1; printf("b=%d\n", s.b);
    s.c = 5; printf("c=%d\n", s.c);
    s.d = 9; printf("d=%u\n", (unsigned)s.d);
    printf("promote: %d\n", s.a + s.d);
    printf("type a: %s\n", _Generic(s.a, _Bool: "_Bool", int: "int", unsigned: "unsigned", default:"other"));
    printf("type d: %s\n", _Generic(s.d, _Bool: "_Bool", int: "int", unsigned: "unsigned", default:"other"));
    return 0;
}
