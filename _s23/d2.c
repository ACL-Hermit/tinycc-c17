#include <stdio.h>
/* Duff's device */
void duff(char *to, const char *from, int count){
    int n = (count + 7) / 8;
    if (!count) return;
    switch (count % 8) {
    case 0: do { *to++ = *from++;
    case 7:      *to++ = *from++;
    case 6:      *to++ = *from++;
    case 5:      *to++ = *from++;
    case 4:      *to++ = *from++;
    case 3:      *to++ = *from++;
    case 2:      *to++ = *from++;
    case 1:      *to++ = *from++;
            } while (--n > 0);
    }
}
int main(void){
    char b[20]=""; duff(b, "abcdefghij", 10); printf("%s\n", b);
    /* continue inside loop nested in switch */
    int i, s=0;
    switch (3) { case 3: for (i=0;i<5;i++){ if (i==2) continue; s+=i; } break; default: s=-1; }
    printf("%d\n", s);
    return 0;
}
