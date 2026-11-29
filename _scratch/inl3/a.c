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

/* 2b. declaration order permutation: prototype first, then the definition. */
int ei_proto(void);
extern inline int ei_proto(void) { return 9; }

/* 3. 'inline' definition whose external definition lives in the other TU.
   Every file-scope declaration here includes 'inline' without 'extern', so
   this is an inline definition: no symbol is emitted here (6.7.4p6-7) and
   calls/address-taking resolve to the external definition in 162+_inline.c. */
inline int ext_def_fn(void) { return 3; }

/* 4. 'inline' definition without any external definition and never
   referenced: no symbol may be emitted. */
inline int inl_unref(void) { return 4; }

/* 5. 'inline' definition followed by an 'inline' redeclaration: still no
   external definition, so no symbol (6.7.4p6). */
inline int inl_redecl(void) { return 7; }
inline int inl_redecl(void);

/* 5b. 6.7.4p7 only looks at *file-scope* declarations: a block-scope
   'extern' declaration must not turn the inline definition into an
   external one, so no symbol may be emitted for inl_block_ext. */
inline int inl_block_ext(void) { return 12; }
void block_extern_decl(void)
{
    extern int inl_block_ext(void);
    (void)0;
}

/* 6. 'static inline': internal linkage, never exported. */
static inline int si_fn(void) { return 5; }

/* 6b. the same name also exists as a 'static inline' in the other TU; the
   two objects must stay distinct (no external linkage, no merge). */
static inline int si_dup(void) { return 6; }

/* 7. GNU inline compatibility: 'gnu_inline' extern inline is *not* a
   'static inline'.  It keeps external linkage but suppresses the standalone
   external definition, so it is an inline-only definition: no symbol is
   emitted here, and a call that is not inlined would reference an external
   symbol (this is what 104_inline.c relies on). */
__attribute__((gnu_inline)) extern inline int gi_fn(void) { return 8; }

int (*p_global)(void) = &ext_def_fn;

int call_static_inline(void) { return si_fn(); }

int main(void)
{
    int fails = 0;
    void check_exports(void);
    int (*ext_addr(void))(void);
    int (*si_dup_addr(void))(void);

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
    /* static inline in two TUs: same source name, distinct objects */
    if (si_dup() != 6 || si_dup_addr()() != 6) {
        printf("static inline duplicate call mismatch\n");
        fails++;
    }
    if ((int (*)(void))si_dup == si_dup_addr()) {
        printf("static inline address not distinct\n");
        fails++;
    }
    if (gi_fn() != 8) {
        printf("gnu_inline call mismatch\n");
        fails++;
    }
    if (ei_unref() != 1 || ei_decl() != 2 || ei_proto() != 9) {
        printf("extern inline call mismatch\n");
        fails++;
    }
    if (inl_block_ext() != 12) {
        printf("block-scope extern inline call mismatch\n");
        fails++;
    }
    block_extern_decl();

    /* symbol emission, checked from the other TU */
    check_exports();

    printf("inline semantics: %s\n", fails ? "FAILED" : "OK");
    return fails != 0;
}
