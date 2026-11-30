#include <stdio.h>
#include <string.h>
struct P { int x, y; };
struct Big { int a[64]; };
static int f(int *p) { int r = p[0]; p[0] = 100; return r; }
/* two compound literals in one full expression must be distinct */
static int g2(int *a, int *b) { return a == b; }
int main(void) {
    /* addresses of two literals in the same call */
    printf("dup: %d\n", g2((int[]){1}, (int[]){2}));
    /* literal used as both args must not alias */
    printf("dup2: %d\n", g2((int[]){1}, (int[]){1}));
    /* compound literal as function argument then modified */
    {
        int *p = (int[]){ 5 };
        printf("mut: %d %d\n", f(p), p[0]);
    }
    /* nested literal in call arg, evaluated per call */
    {
        int i, s = 0;
        for (i = 0; i < 3; i++) s += f((int[]){ i });
        printf("percall: %d\n", s);
    }
    /* conditional where only one literal is evaluated */
    {
        int i, s = 0;
        for (i = 0; i < 3; i++) {
            int *p = (i & 1) ? (int[]){ i, 1 } : (int[]){ i, 2 };
            s += p[0] * 10 + p[1];
        }
        printf("condloop: %d\n", s);
    }
    /* struct literal by value in a loop retains values */
    {
        int i;
        struct P acc = {0,0};
        for (i = 0; i < 4; i++) {
            struct P p = (struct P){ .x = i, .y = i * i };
            acc.x += p.x; acc.y += p.y;
        }
        printf("acc: %d %d\n", acc.x, acc.y);
    }
    /* compound literal assigned to struct member via pointer */
    {
        struct P p;
        struct P *q = &p;
        *q = (struct P){ .y = 3 };
        printf("asg: %d %d\n", p.x, p.y);
    }
    /* address of literal in a loop escapes to outer scope but stays in block */
    {
        int *arr[3]; int i;
        for (i = 0; i < 3; i++) arr[i] = (int[]){ i };
        /* UB to read after block; just check they were written distinct */
        printf("esc: %d\n", arr[0] != arr[1] && arr[1] != arr[2]);
    }
    /* literal holding pointer to another literal */
    {
        struct { int *p; } s = (struct { int *p; }){ (int[]){ 42 } };
        printf("nestedptr: %d\n", *s.p);
    }
    /* comma operator with literals: left literal discarded, right used */
    {
        int *p = ((int[]){ 1 }, (int[]){ 7 });
        printf("comma: %d\n", *p);
    }
    /* sizeof compound literal with nested designators does not eval */
    {
        int calls = 0;
        size_t n = sizeof((struct Big){ .a[calls++] = 1 });
        printf("sznested: %d %d\n", (int)n, calls);
    }
    return 0;
}
