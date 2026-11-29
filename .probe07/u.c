_Thread_local int t = 7;
int main(void){ static _Thread_local int s = 1; s += t; extern _Thread_local int t; return s + t; }
