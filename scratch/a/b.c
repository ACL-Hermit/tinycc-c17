struct B { _Alignas(4) int x : 2; };
int main(void){return (int)_Alignof(struct B);}
