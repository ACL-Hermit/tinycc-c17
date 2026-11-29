struct S { char c; double fam[]; };
_Static_assert(sizeof(struct S) == sizeof(double), "size pad");
_Static_assert(_Alignof(struct S) == _Alignof(double), "align fam");
int main(void){ return 0; }
