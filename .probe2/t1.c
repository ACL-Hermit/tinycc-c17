int printf(const char *, ...);
unsigned long __builtin_strlen(const char*);
static const char *identity(int which)
{
    const char *a = __func__;
    if (which) { const char *b = __func__; return b; }
    return a;
}
int main(void)
{
    printf("%s\n", __func__);
    printf("sizeof=%zu\n", sizeof(__func__));
    printf("id=%d\n", identity(0) == identity(1));
    return 0;
}
