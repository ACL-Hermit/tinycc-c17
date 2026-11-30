#include <stdio.h>
int f(int n){int s=0;switch(n){case 1: s=1; case 2: { int x=5; s+=x; } break; case 3: s=3;}return s;}
int main(){printf("%d %d %d %d\n",f(1),f(2),f(3),f(9));return 0;}
