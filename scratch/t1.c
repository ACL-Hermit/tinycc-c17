#include <stdio.h>
struct S { int x, y; };
struct Node { int val; struct Node *next; };
static struct Node n = { .next = &(struct Node){ .val = 42 } };
static struct Node n2 = { .val = 1, .next = &(struct Node){ .val = 2, .next = &(struct Node){ .val = 3 } } };
static int *gp = &(int){ 7 };

int main(void)
{
    int i;
    /* conditional branches with distinct literals */
    for (i = 0; i < 3; i++) {
        struct S s = i % 2 ? (struct S){ .x = 1 } : (struct S){ .y = 2 };
        printf("cond %d: %d %d\n", i, s.x, s.y);
    }
    /* assignment in loop of literal with omitted designators */
    for (i = 0; i < 3; i++) {
        struct S s;
        s = (struct S){ .y = i };
        printf("asg %d: %d %d\n", i, s.x, s.y);
    }
    printf("global chain: %d %d %d %d\n", n.next->val, n2.val, n2.next->val, n2.next->next->val);
    printf("gp: %d\n", *gp);
    /* modifiable lvalue */
    printf("preinc: %d\n", ++((int[]){0})[0]);
    {
        int x = 5;
        struct Node b = { .next = &(struct Node){ .val = x } };
        printf("block: %d\n", b.next->val);
    }
    /* nested partial override vs whole subobject replacement */
    {
        struct O { struct S s; struct S t; } o = (struct O){ .s = { .y = 1 }, .s.x = 3, .t = (struct S){ .y = 9 } };
        printf("nested: %d %d %d %d\n", o.s.x, o.s.y, o.t.x, o.t.y);
    }
    return 0;
}
