_Thread_local int a;
static _Thread_local int b = 5;
_Thread_local static int c = 6;
extern _Thread_local int a;
_Thread_local int (*fp)(void);
struct S { int x; };
_Thread_local struct S s;
_Thread_local int arr[3] = {1,2,3};
_Thread_local struct S s2 = {9};
int get(void) { return 42; }
_Thread_local int (*fp2)(void) = get;
int main(void){ return 0; }
