int printf(const char*, ...);
int main(void){
  int a[4]; int f(void);
  const int ci = 0; volatile int vi = 0;
  printf("array %d\n", _Generic(a, int*:1, default:0));
  printf("fn %d\n", _Generic(f, int(*)(void):1, default:0));
  printf("const %d\n", _Generic(ci, int:1, default:0));
  printf("volatile %d\n", _Generic(vi, int:1, default:0));
  printf("default %d\n", _Generic(1L, int:1, default:7));
  return 0;
}
