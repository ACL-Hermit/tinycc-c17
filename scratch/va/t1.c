#define V0(...) <__VA_ARGS__>
#define V1(a, ...) <a|__VA_ARGS__>
#define V2(a, b, ...) <a|b|__VA_ARGS__>
V0()
V0(1)
V0(1,2,3)
V1(1)
V1(1,)
V1(1,2)
V1(1,2,3)
V2(1,2)
V2(1,2,3,4)
V0((1,2))
V1(0,(1,2))
V1((1,2),3)
