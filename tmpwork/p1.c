void (*fp)(void);
int *pi(void);
_Static_assert(sizeof(fp)==sizeof(void*), "ptr size");
_Static_assert(__builtin_types_compatible_p(typeof(fp), void (*)(void)), "ptr to fn");
void call(void) { fp(); }
