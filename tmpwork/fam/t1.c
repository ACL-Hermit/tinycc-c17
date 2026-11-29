struct S { int x; int fam[]; };
_Static_assert(sizeof(struct S) == sizeof(int), "size");
_Static_assert(_Alignof(struct S) == _Alignof(int), "align");
int main(void){ return 0; }
