/* Second TU for 162_inline.c: provides the external definition of
   ext_def_fn(), plus an internal-linkage inline function of the same name
   as the one in the first TU, and probes which symbols the first TU
   exported.  A weak reference resolves to 0 when the defining TU did not
   export it.  The probe uses __asm__ labels so that probing a name never
   declares a second, conflicting type for a function defined here. */

int printf(const char *, ...);

int ext_def_fn(void) { return 3; }

int (*ext_addr(void))(void) { return ext_def_fn; }

/* same name and body as the 'static inline' in the first TU, but a
   different object: internal linkage must not merge the two. */
static inline int si_dup(void) { return 6; }
int (*si_dup_addr(void))(void) { return si_dup; }

/* symbol probe by name (works for functions and objects alike).  The
   address is read through a volatile SIZE_TYPE object: no mask narrower
   than the pointer width is applied (a 32-bit ~0u would truncate upper
   address bits), and the weak array-to-pointer decay cannot be folded
   to a non-zero constant. */
#define GOT(f) \
    { \
        __attribute__((weak)) extern char probe_##f[] __asm__(#f); \
        volatile __SIZE_TYPE__ addr_ = (__SIZE_TYPE__)probe_##f; \
        printf("%d %s\n", !!addr_, #f); \
    }

void check_exports(void)
{
    /* 1: external definition */
    GOT(ei_unref)
    GOT(ei_decl)
    GOT(ei_proto)
    GOT(ext_def_fn)
    GOT(main)

    /* 0: inline definitions without external definition */
    GOT(inl_unref)
    GOT(inl_redecl)
    GOT(inl_block_ext)

    /* 0: internal linkage / inline-only definition */
    GOT(si_fn)
    GOT(si_dup)
    GOT(gi_fn)
}
