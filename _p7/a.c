#define S(...) #__VA_ARGS__
#define V0(...) [__VA_ARGS__]
#define V1(a, ...) [a][__VA_ARGS__]
#define P(...) P ## __VA_ARGS__
#define Q(...) __VA_ARGS__ ## S
#define G(fmt, ...) g(fmt, ##__VA_ARGS__)
A S()
A S(a,)
A S( 1 ,  /*c*/ 2 , "a\"b" )
A V0()
A V1(1,)
A P()
A P(1, 2)
A Q()
A Q(1, 2)
A G("x")
A G("x", 1, 2)
