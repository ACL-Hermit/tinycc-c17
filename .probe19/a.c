extern int printf(const char*,...);
inline int ext(void){return 3;}
inline int unref(void){return 4;}
inline int blk(void){return 12;}
void d(void){ extern int blk(void); }
extern int (*pa)(void);
int main(void){ printf("%d %d %d pa=%d\n", ext(), unref(), blk(), pa==ext); return 0;}
