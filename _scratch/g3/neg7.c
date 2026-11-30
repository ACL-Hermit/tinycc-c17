int main(void){ int x=0; int n=3; int v[n]; return _Generic(x, int(*)[n]:1, default:0); }
