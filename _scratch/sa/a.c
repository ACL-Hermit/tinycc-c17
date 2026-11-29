_Static_assert(1, "file");
_Static_assert(1);
struct S {
    int a;
    _Static_assert(1, "middle");
    int b : 3;
    union { struct { int x; }; _Static_assert(sizeof(int)==4, "anon"); };
    _Static_assert(1, "end");
};
struct Only { _Static_assert(1, "only"); };
struct Fam { int n; int fam[]; _Static_assert(1, "after fam"); };
typedef struct { _Static_assert(1, "td"); int z; } TD;
int main(void) {
    _Static_assert(1, "before");
    int x = 0; (void)x;
    _Static_assert(1, "after");
    { _Static_assert(sizeof(struct Only) >= 0, "nested"); }
    for (_Static_assert(1, "init"); x < 1; x++) ;
    return sizeof(struct Only) != 0;
}
