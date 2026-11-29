#define S(...) #__VA_ARGS__
#define S1(a,...) #a ":" #__VA_ARGS__
S()
S(1)
S(1,2,3)
S(  a  ,   b  )
S(a/**/b)
S("str\n" 'c')
S( )
S1(x)
S1(x, y,z)
#define L(...) [,##__VA_ARGS__]
#define R(...) [__VA_ARGS__##,]
#define M2(a, ...) [a , ## __VA_ARGS__]
L()
L(1)
R()
R(1)
M2(1)
M2(1,2)
#define OUTER(...) INNER(__VA_ARGS__)
#define INNER(a,b) a*b
OUTER(1,2)
#define CAT(a,b) a ## b
#define XCAT(a,b) CAT(a,b)
#define X 1
XCAT(X,2)
CAT(X,2)
#define F(x) G(x)
#define G(x) x+1
F(2)
#define REC(...) __VA_ARGS__ REC
REC(1)
