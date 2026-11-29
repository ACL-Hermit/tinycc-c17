union u { _Static_assert(1, "union ok"); int a; };
union v { _Static_assert(sizeof(int) == 4, "sz"); };
struct s { _Static_assert(1, "only"); };
struct t { int a:3; _Static_assert(1, "bits"); int b:5; };
struct n { struct { _Static_assert(1, "anon"); int x; }; };
_Static_assert(1 /* one arg */);
int main(void){ return 0; }
