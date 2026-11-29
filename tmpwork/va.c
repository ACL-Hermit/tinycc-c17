#define E1(...) f(0, ##__VA_ARGS__)
#define E2(a, ...) f(a, ##__VA_ARGS__)
#define E3(...) f(__VA_ARGS__)
#define S1(x) #x
#define S2(...) #__VA_ARGS__
#define C1(a, ...) a ## __VA_ARGS__
#define C2(...) g(x, ##__VA_ARGS__)
#define N(a, ...) h(a, __VA_ARGS__)
#define SS(...) S1(__VA_ARGS__)

E1()
E1(1)
E1(1, 2)
E2(1)
E2(1, 2)
E3()
E3(1, 2)
S1()
S2()
S2(1, 2)
S2(,)
SS(1, 2)
C1(a)
C1(a, b)
C2()
C2(1)
C2(1, 2)
N(1, 2)
#define EMPTY
E3(EMPTY)
E1(EMPTY)
#define PASSTO(x) x
E3(PASSTO())
