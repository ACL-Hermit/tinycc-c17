_Thread_local int t;
void f(void) { extern _Thread_local int t; t = 5; }
int main(void){ f(); return t != 5; }
