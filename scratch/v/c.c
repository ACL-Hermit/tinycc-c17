#define S(...) #__VA_ARGS__
#define S2(a,...) #a "|" #__VA_ARGS__
S( a ,  b )
S(a,)
S(,)
S2(x,)
S2(,y)
#define STR(x) #x
STR(  hello   world  )
STR("q\"" )
STR( 'x' )
STR(a+b)
STR(a  +  +b)
STR(-1)
STR(1.0e+5)
#define CAT(a,b) a##b
#define CAT2(a,b) CAT(a,b)
#define AB 1
CAT2(A,B)
#define EMPTY
CAT(x, EMPTY)
#define f(x) g(x)
#define h(x) f(x)
h(1)
