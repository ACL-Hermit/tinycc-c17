void (* restrict fp)(void);
_Static_assert(__builtin_types_compatible_p(typeof(fp), void (*)(void)), "ptr to fn");
