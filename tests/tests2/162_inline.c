/* C17 6.7.4 inline semantics: linkage and symbol emission.
   Compiled together with 162+_inline.c, which provides the one external
   definition of ext_def_fn() and probes the exported symbols.  */

extern int printf(const char *, ...);

/* 1. 'extern inline' always provides an external definition, even when the
   function is never referenced in this TU (C17 6.7.4p7). */
extern inline int ei_unref(void) { return 1; }

/* 2. 'extern inline' definition followed by a plain declaration. */
extern inline int ei_decl(void) { return 2; }
int ei_decl(void);

/* 3. 'inline' definition whose external definition lives in the other TU.
   Calls and address-taking here must resolve to that external symbol. */
inline int ext_def_fn(void) { return 3; }
int ext_def_fn(void);

/* 4. 'inline' definition without any external definition and never
   referenced: no symbol may be emitted. */
inline int inl_unref(void) { return 4; }

/* 5. 'inline' definition followed by an 'inline' redeclaration: still no
   external definition, so no symbol (6.7.4p6). */
inline int inl_redecl(void) { return 7; }
inline int inl_redecl(void);

/* 6. 'static inline': internal linkage, never exported. */
static inline int si_fn(void) { return 5; }

/* 7. GNU inline compatibility: 'gnu_inline' extern inline is emitted like
   a static inline (this is what 104_inline.c relies on). */
__attribute__((gnu_inline)) extern inline int gi_fn(void) { return 8; }

int (*p_global)(void) = &ext_def_fn;

int call_static_inline(void) { return si_fn(); }

int main(void)
{
    int fails = 0;
    void check_exports(void);
    int (*ext_addr(void))(void);

    /* the external definition in 162+_inline.c must be used, so the
       address taken here and there is the same object */
    if (&ext_def_fn != ext_addr()) {
        printf("inline address mismatch\n");
        fails++;
    }
    if (p_global != ext_addr()) {
        printf("initializer address mismatch\n");
        fails++;
    }
    if (ext_def_fn() != 3 || (*p_global)() != 3 || ext_addr()() != 3) {
        printf("inline call mismatch\n");
        fails++;
    }
    if (call_static_inline() != 5) {
        printf("static inline call mismatch\n");
        fails++;
    }
    if (gi_fn() != 8) {
        printf("gnu_inline call mismatch\n");
        fails++;
    }

    /* symbol emission, checked from the other TU */
    check_exports();

    printf("inline semantics: %s\n", fails ? "FAILED" : "OK");
    return fails != 0;
}
