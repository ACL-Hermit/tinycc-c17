_Thread_local int a;
static _Thread_local int b = 1;
_Thread_local static int c;
extern _Thread_local int d;
int main(void) { static _Thread_local int e = 2; static _Thread_local int f; extern _Thread_local int a; return e + f + b + c + d + a - 3 ? 1 : 0; }
