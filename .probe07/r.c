_Thread_local extern int x;
extern _Thread_local int y;
static _Thread_local int z = 3;
_Thread_local static int w;
int main(void){ return x+y+z+w; }
