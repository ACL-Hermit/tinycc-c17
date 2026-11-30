#include <stdio.h>
#include <wchar.h>
int main(void) {
    printf("[%s]\n", u8"héllo");
    printf("%zu %zu %zu\n", sizeof(u8"a"), sizeof(u"a"), sizeof(U"a"));
    printf("%zu %zu %zu\n", sizeof(u8'a'), sizeof(u'a'), sizeof(U'a'));
    printf("%d %d %d\n", (int)u'a', (int)u'\u00e9', (int)U'\U0001F600');
    printf("%zu %zu\n", sizeof(u"é"), sizeof(U"é"));
    return 0;
}
