#define V(...) __VA_ARGS__
#define S(...) #__VA_ARGS__
#define S1(a,...) #a
#define S2(a,...) #__VA_ARGS__
S1()
S2()
V(a)(b)
#define F(...) V(__VA_ARGS__)
F()
#define G(x, ...) x
G(1)
#define H(...) [__VA_ARGS__]
H()
H(,)
H(a,)
#define CAT(a,b) a##b
#define J(...) CAT(__VA_ARGS__)
J(x,y)
#define N(x,...) N2(x, __VA_ARGS__)
#define N2(a,b) a+b
N(1,2)
#define W(...) f( , ## __VA_ARGS__ )
W()
W(1)
