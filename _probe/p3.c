int main(void){
  for (int i = 0, j = 1; i < j; i++) {}
  for (_Static_assert(1,"x"); 0; ) {}
  return 0;
}
