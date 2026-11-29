#define A(a, ...) [a] [__VA_ARGS__]
#define B(...) [__VA_ARGS__]
#define S(x) #x
#define SS(...) #__VA_ARGS__
A(1,(2,3))
B((1,2),3)
B()
SS((1,2),3)
#define C(a,b,...) a b __VA_ARGS__
C(1,2)
C(1,2,3,4)
#define D(...) 1
D(a,b,c)
#define E(a) #a
E(__VA_ARGS__)
