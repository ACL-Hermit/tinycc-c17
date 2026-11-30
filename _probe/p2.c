#include <stdio.h>
#include <stddef.h>
struct A { char c; double d[]; };
struct B { double d; char c; char fam[]; };
int main(void){
  printf("A off=%d size=%d B off=%d size=%d\n",
    (int)offsetof(struct A,d), (int)sizeof(struct A),
    (int)offsetof(struct B,fam), (int)sizeof(struct B));
  struct B *p = malloc(sizeof(struct B) + 5);
  p->d = 1.5; p->c = 'x';
  int i; for (i=0;i<5;i++) p->fam[i] = i;
  struct B q = *p;   /* copies base only */
  printf("%d %d %d\n", (int)sizeof q, (int)(q.d), q.c);
  struct B r = {2.5,'y',{1,2,3}};
  printf("%d %d %d %d\n", (int)sizeof r, (int)r.d, r.c, r.fam[2]);
  return 0;
}
