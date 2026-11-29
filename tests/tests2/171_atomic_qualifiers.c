/* c17-08: _Atomic type qualifier/specifier and <stdatomic.h>.
   Built with -std=c17 -stdatomic.h; see tests/tests2/Makefile.  */
#include <stdatomic.h>
#include <stdio.h>

/* _Atomic(T) as a type specifier, at file scope and inside a struct */
static _Atomic(int) g_int;
struct holder {
    _Atomic(long) value;
    atomic_short flag_like;
    _Atomic(char) pad;
};

/* _Atomic as a qualifier on another declaration specifier */
static int _Atomic g_qualified;
static _Atomic(unsigned int) g_unsigned;
_Atomic _Bool g_bool;

/* plain initialization of an atomic object is allowed (C17 6.7.9) */
static _Atomic(int) g_initd = 7;

#define CHECK(cond) printf("%s: %s\n", #cond, (cond) ? "ok" : "FAIL")

int main(void)
{
    _Atomic(int) a;
    _Atomic(unsigned char) uc;
    _Atomic(long long) ll;
    int plain;
    struct holder h;

    /* _Atomic(T) and T _Atomic must have the same size/alignment as T */
    CHECK(sizeof(a) == sizeof(int));
    CHECK(sizeof(_Atomic(long)) == sizeof(long));
    CHECK(_Alignof(_Atomic(int)) == _Alignof(int));
    CHECK(sizeof(atomic_int) == sizeof(int));
    CHECK(sizeof(atomic_char) == sizeof(char));
    CHECK(sizeof(atomic_llong) == sizeof(long long));
    CHECK(sizeof(atomic_size_t) == sizeof(size_t));
    CHECK(ATOMIC_INT_LOCK_FREE == 2);
    CHECK(ATOMIC_CHAR_LOCK_FREE == 2);
    CHECK(ATOMIC_POINTER_LOCK_FREE == 2);

    /* atomic_init is a relaxed store, usable on an uninitialized object */
    atomic_init(&a, 1);
    atomic_init(&g_int, 5);
    atomic_init(&g_qualified, 6);
    atomic_init(&g_unsigned, 7);
    atomic_init(&uc, 200);
    atomic_init(&ll, -1LL);
    atomic_init(&h.value, 11);
    atomic_init(&h.flag_like, 12);
    atomic_init(&h.pad, 'x');
    CHECK(g_initd == 7);

    /* atomic_load / atomic_store round trip */
    atomic_store(&a, 41);
    CHECK(atomic_load(&a) == 41);
    CHECK(atomic_load_explicit(&a, memory_order_relaxed) == 41);
    atomic_store_explicit(&a, 42, memory_order_relaxed);
    CHECK(atomic_load_explicit(&a, memory_order_seq_cst) == 42);
    CHECK(atomic_load(&g_int) == 5);
    CHECK(atomic_load(&g_qualified) == 6);
    CHECK(atomic_load(&g_unsigned) == 7u);
    CHECK(atomic_load(&uc) == 200);
    CHECK(atomic_load(&ll) == -1LL);
    CHECK(atomic_load(&h.value) == 11);
    CHECK(atomic_load(&h.flag_like) == 12);
    CHECK(atomic_load(&h.pad) == 'x');

    /* atomic_load result is the value type, not an atomic type */
    plain = atomic_load(&a);
    plain += 1;
    CHECK(plain == 43);

    /* atomic_exchange returns the previous value */
    CHECK(atomic_exchange(&a, 100) == 42);
    CHECK(atomic_load(&a) == 100);
    CHECK(atomic_exchange_explicit(&a, 101, memory_order_acq_rel) == 100);
    CHECK(atomic_load(&a) == 101);
    CHECK(atomic_exchange(&ll, 8LL) == -1LL);
    CHECK(atomic_load(&ll) == 8LL);

    /* atomic_fetch_add returns the previous value and then adds */
    CHECK(atomic_fetch_add(&a, 5) == 101);
    CHECK(atomic_load(&a) == 106);
    CHECK(atomic_fetch_add_explicit(&a, 4, memory_order_seq_cst) == 106);
    CHECK(atomic_load(&a) == 110);
    CHECK(atomic_fetch_add(&uc, 55) == 200);
    CHECK(atomic_load(&uc) == 255);
    atomic_init(&uc, 1);
    CHECK(atomic_fetch_add(&uc, 1) == 1);
    CHECK(atomic_load(&uc) == 2);
    atomic_init(&ll, 1000000LL);
    CHECK(atomic_fetch_add(&ll, 1000000LL) == 1000000LL);
    CHECK(atomic_load(&ll) == 2000000LL);
    CHECK(atomic_fetch_add(&h.value, 1L) == 11L);
    CHECK(atomic_load(&h.value) == 12L);

    /* fetch_sub and the bitwise RMW family are derived from the same
       __atomic_* builtins */
    atomic_init(&a, 10);
    CHECK(atomic_fetch_sub(&a, 3) == 10);
    CHECK(atomic_load(&a) == 7);
    CHECK(atomic_fetch_or(&a, 8) == 7);
    CHECK(atomic_load(&a) == 15);
    CHECK(atomic_fetch_and(&a, 12) == 15);
    CHECK(atomic_load(&a) == 12);
    CHECK(atomic_fetch_xor(&a, 15) == 12);
    CHECK(atomic_load(&a) == 3);

    /* compare_exchange_strong updates the expected value on failure */
    atomic_init(&a, 1);
    {
        int expected = 1;
        CHECK(atomic_compare_exchange_strong(&a, &expected, 2) == 1);
        CHECK(atomic_load(&a) == 2);
        CHECK(expected == 1);
        expected = 5;
        CHECK(atomic_compare_exchange_strong(&a, &expected, 3) == 0);
        CHECK(atomic_load(&a) == 2);
        CHECK(expected == 2);
    }

    /* atomic_flag: clear/test_and_set */
    {
        atomic_flag f = ATOMIC_FLAG_INIT;
        CHECK(atomic_flag_test_and_set(&f) == 0);
        CHECK(atomic_flag_test_and_set(&f) == 1);
        atomic_flag_clear(&f);
        CHECK(atomic_flag_test_and_set(&f) == 0);
        CHECK(atomic_flag_test_and_set_explicit(&f, memory_order_seq_cst) == 1);
        atomic_flag_clear_explicit(&f, memory_order_seq_cst);
        CHECK(atomic_flag_test_and_set(&f) == 0);
    }

    /* atomic_bool and atomic_init through a pointer to a plain integer,
       as required by 7.17.2.1 */
    {
        atomic_bool b;
        int isz = 0;
        atomic_init(&b, 0);
        CHECK(atomic_load(&b) == 0);
        atomic_store(&b, 1);
        CHECK(atomic_load(&b) == 1);
        CHECK(atomic_exchange(&b, 0) == 1);
        CHECK(atomic_load(&b) == 0);
        CHECK(atomic_is_lock_free(&isz) == 1);
        CHECK(atomic_is_lock_free(&ll) == 1);
    }

    /* ATOMIC_VAR_INIT and kill_dependency */
    {
        atomic_int vi = ATOMIC_VAR_INIT(9);
        CHECK(ATOMIC_VAR_INIT(9) == 9);
        CHECK(kill_dependency(atomic_load(&vi)) == 9);
        CHECK(atomic_load(&vi) == 9);
    }

    /* fences are callable and order values match the __ATOMIC_* macros */
    atomic_thread_fence(memory_order_seq_cst);
    atomic_signal_fence(memory_order_acquire);
    CHECK(memory_order_relaxed == __ATOMIC_RELAXED);
    CHECK(memory_order_consume == __ATOMIC_CONSUME);
    CHECK(memory_order_acquire == __ATOMIC_ACQUIRE);
    CHECK(memory_order_release == __ATOMIC_RELEASE);
    CHECK(memory_order_acq_rel == __ATOMIC_ACQ_REL);
    CHECK(memory_order_seq_cst == __ATOMIC_SEQ_CST);

    puts("done");
    return 0;
}
