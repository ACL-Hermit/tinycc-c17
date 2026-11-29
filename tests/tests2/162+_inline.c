/* Second TU for 162_inline.c: provides the external definition of
   ext_def_fn() and probes which symbols the first TU emitted.  A weak
   reference resolves to 0 when the defining TU did not export it. */

int printf(const char *, ...);

int ext_def_fn(void) { return 3; }

int (*ext_addr(void))(void) { return ext_def_fn; }

/* symbol probe by name (works for functions and objects alike) */
#define GOT(f) \
    __attribute__((weak)) extern char f[]; \
    printf("%d %s\n", !!((__SIZE_TYPE__)f & ~0u), #f);

void check_exports(void)
{
    /* 1: external definition */
    GOT(ei_unref)
    GOT(ei_decl)
    GOT(ext_def_fn)
    GOT(main)

    /* 0: inline definitions without external definition */
    GOT(inl_unref)
    GOT(inl_redecl)

    /* 0: internal linkage */
    GOT(si_fn)
    GOT(gi_fn)
}
