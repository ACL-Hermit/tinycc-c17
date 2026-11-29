#define X(a, ...) a, ## __VA_ARGS__
#define Q(...) f(0, ##__VA_ARGS__)
#define R(a, ...) [a|##__VA_ARGS__|]
#define T(a, ...) a ## __VA_ARGS__
A X(1) B
A X(1,2) B
A Q() B
A Q(1) B
A T(1,) B
A T(,1) B
