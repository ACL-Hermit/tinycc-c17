int main(void)
{
    struct S { int x; union { int x; int y; }; };
    return 0;
}
