struct Fam { int n; int fam[]; _Static_assert(1,"f"); }; int main(){return sizeof(struct Fam);}
