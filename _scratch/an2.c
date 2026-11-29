#include <stdio.h>
struct N {
    union { struct { int x, y; }; struct { int w, h; }; };
    struct { int z; union { int u; }; };
};
struct P { int k; struct { int m; }; };
int main(void){
    struct N n; n.x=1; n.y=2; n.z=3; n.u=4; n.w=9;
    printf("%d %d %d %d %d\n", n.x,n.y,n.z,n.u,(int)sizeof n);
    struct N m = { .x=1, .y=2, .z=3, .u=4 };
    printf("%d %d %d %d\n", m.x,m.y,m.z,m.u);
    struct N q = { {1,2}, {3,4} };
    printf("%d %d %d %d\n", q.x,q.y,q.z,q.u);
    struct P p = { 1, 2 };
    printf("%d %d\n", p.k, p.m);
    printf("%d %d %d\n", (int)sizeof(struct P), (int)__builtin_offsetof(struct N,z), (int)__builtin_offsetof(struct N,u));
    return 0;
}
