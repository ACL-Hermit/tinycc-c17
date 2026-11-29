_Thread_local int g;
static _Thread_local int sg = 3;
_Thread_local static int gs = 4;
extern _Thread_local int eg;
_Thread_local extern int ge;
int main(void){
  static _Thread_local int b;
  static _Thread_local int c = 5;
  extern _Thread_local int eg;
  _Thread_local extern int ge;
  return b + c + sg + gs + eg + ge + g;
}
