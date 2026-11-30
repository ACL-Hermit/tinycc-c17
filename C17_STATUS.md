# C17 (ISO/IEC 9899:2018) support status

This document describes how the `tinycc-c17` tree tracks C17, what is
implemented, and what is known to be missing.  It reflects the source at
the time of the `c17-01` … `c17-30` series and is meant to be read next to
the code and the tests it points at.

## 1. Selecting the standard

`__STDC_VERSION__` is emitted from `tccpp.c` (`tcc_define_symbol()`):

```c
cstr_printf(cs, "#define __STDC_HOSTED__ %d\n", s1->nostdlib ? 0 : 1);
cstr_printf(cs, "#define __STDC_VERSION__ %dL\n", s1->cversion);
```

`s->cversion` defaults to `199901` (`libtcc.c`, `tcc_new()`), i.e. **no
`-std=` flag means C99 mode**, not C17.  `tcc.h` documents the field as
`unsigned int cversion; /* 199901 (the default), 201112, 201710, ... */`.

`-std=` is handled in `libtcc.c` (`TCC_OPTION_std`).  Only the exact
spellings below are recognised (a plain `strcmp`, so e.g. `-std=c170` is
not accepted); anything else is ignored exactly as before the `c17-*`
series, and `gnu_ext` is left untouched.

| spelling | `__STDC_VERSION__` | GNU extensions |
| --- | --- | --- |
| *(no flag)* | `199901L` | on |
| `c99`, `gnu99`, `iso9899:1999` | `199901L` | off / on / off |
| `c11`, `gnu11`, `iso9899:2011` | `201112L` | off / on / off |
| `c17`, `c18`, `iso9899:2017`, `iso9899:2018` | `201710L` | off |
| `gnu17`, `gnu18` | `201710L` | on |

The rule is uniform: an `=gnu…` spelling sets `s->gnu_ext = 1`, every
other recognised spelling is strict ISO and clears it.  `-std=` also
clears `s->ms_extensions`, so declarator-less tagged members are only
accepted again with `-fms-extensions`.  `c17` and `c18`, and
`iso9899:2017`/`iso9899:2018`, are aliases of the same revision;
repeating the option is allowed and the last one wins.

Because strict ISO mode turns `gnu_ext` off, GNU-only syntax (statement
expressions, `case 1 ... 2:`, `typeof`, computed goto, …) is rejected
under `-std=c17`.  Diagnostics follow `-Wall`/`-Werror`/`-pedantic`
(`warn_pedantic`, `warn_error` in `TCCState`); `-pedantic` only widens
the warnings, `-Werror` turns them into errors.  `tests/tests2/156_typeof_unqual.c`
is the existing `-Wall -Werror` regression test, and
`tests/tests2/159_std_c17.c` (driven by the special `T1` rule in
`tests/tests2/Makefile`) re-compiles one program once per spelling above
and checks both `__STDC_VERSION__` and whether GNU extensions are live.

Debug info follows the revision too: `tccdbg.c` emits `DW_LANG_C17` for
`cversion >= 201710`, `DW_LANG_C11` for `>= 201112`, and `DW_LANG_C99`
otherwise.

## 2. Language features

The C11 features that C17 inherits, as they exist in this tree:

- `_Generic` — type-generic selection with qualifier stripping and
  lvalue conversion of the controlling expression (C17 DR 481), array
  and function decay, and a `default:` association (`tccgen.c`,
  `parse_generic`).  Used by `include/tgmath.h`.
- `_Static_assert` — file scope, block scope, and inside struct/union
  bodies, with the C11 two-argument form (`c17-02`).
- `_Alignas` / `_Alignof` and `include/stdalign.h` (`alignas`, `alignof`)
  (`c17-04`).  `_Alignof` follows the C11 rule of not evaluating its
  operand.
- `_Noreturn` (`TOK_NORETURN3`) and `include/stdnoreturn.h`
  (`#define noreturn _Noreturn`), tracked on the function type
  (`func_noreturn`), so repeated declarations agree (`c17-05`).
- `_Atomic` both as a type qualifier and as a type specifier
  (`parse_atomic`, `VT_ATOMIC`), plus `include/stdatomic.h` (`c17-08`).
- `_Thread_local` with the C17 restrictions diagnosed: not on function
  parameters, not in a type name, not combined with `typedef`, not on
  functions, and block-scope `_Thread_local` must be `static`/`extern`
  (`c17-07`).
- Anonymous structs and unions, including nesting, initialization and
  member lookup (`c17-06`).
- Duplicate/benign type qualifiers, benign typedef redefinition
  (`c17-12`), `restrict` on pointers and array parameters (`c17-15`),
  `inline` linkage rules of 6.7.4 (`c17-19`), enum compatibility and
  trailing commas (`c17-22`), flexible array members (`c17-21`),
  which are rejected as bit-fields and only recognised after at least
  one named member (6.7.2.1p18), `_Bool`/bit-field layout and promotion
  (`c17-20`), `__func__` in
  nested blocks and inline functions (`c17-18`), switch/`case` handling
  (`c17-23`), integer constant expressions and array/`case` bounds
  (`c17-24`), variadic macros and `__VA_ARGS__` (`c17-16`).
- Compound literals, including lifetime and nested designated
  initializers (`c17-13`); VLAs with correct `sizeof` side effects
  (`c17-14`).
- Universal character names in identifiers and strings (`c17-17`), and
  the C11 literal families `u""`, `U""`, `u8""`, `u'x'`, `U'x'`.
- Hexadecimal floating constants.

## 3. Headers

`<stdint.h>` and `<inttypes.h>` are **not** bundled: they come from the
system libc (glibc, musl, BSD, …), which builds them on the
compiler-provided macros described below.  The only in-tree copies are
`win32/include/stdint.h`/`inttypes.h`, used by the Windows target.
`tests/tests2/165_stdint_inttypes.c` pins the widths, limits and `PRI*`/
`SCN*` macros of whichever header the target provides.

Bundled in `include/`: `stdalign.h`, `stdnoreturn.h`, `stdatomic.h`,
`stdbool.h`, `stddef.h` (`max_align_t` only for `__STDC_VERSION__ >=
201112L`), `float.h`, `limits.h`, `tgmath.h`, `stdarg.h`/`varargs.h`,
and `complex.h` (a guard that `#error`s, see below).  Hosted runtime
headers (`<stdio.h>`, `<stdlib.h>`, `<string.h>`,
`<threads.h>`, the `mbrtoc16`/`c16rtomb`/`mbrtoc32`/`c32rtomb` family of
`<uchar.h>`, …) are taken from the system libc; TCC does not ship its own.

`stdint.h`/`inttypes.h` are built on the compiler-provided
`__INT8_TYPE__` … `__INTMAX_TYPE__`, `__INT_FAST{8,16,32,64}_TYPE__`,
`__INT64_C_SUFFIX__`/`__UINT64_C_SUFFIX__` and `__PRI64_PREFIX`/
`__PRIPTR_PREFIX` macros in `include/tccdefs.h` (`c17-27`), which are
matched to the target ABI (`long`-based fast types on LP64 Linux,
`int`-based elsewhere).  `include/tgmath.h` deliberately omits the
complex-only macros of 7.25p6 (`carg`, `cimag`, `conj`, …) because there
is no `_Complex` type to call them on (`c17-28`); everything else
dispatches through `_Generic`.

`include/tccdefs.h` defines, for `__STDC_VERSION__ >= 201112L`:

```c
#define __STDC_NO_ATOMICS__ 1
#define __STDC_NO_COMPLEX__ 1
#define __STDC_NO_THREADS__ 1
/* non-Windows only: */
#define __STDC_UTF_16__ 1
#define __STDC_UTF_32__ 1
```

These are deliberately conservative "not fully conforming" markers; see
the caveats in §4 — in particular `__STDC_NO_ATOMICS__` is defined even
though the `__atomic_*` builtins and `<stdatomic.h>` do work.

## 4. Known limitations

**Complex numbers.**  `_Complex` and `_Imaginary` are not implemented;
they are compile-time errors, `__STDC_NO_COMPLEX__` is `1`, and
`<complex.h>` starts with `#error "<complex.h> is not supported: _Complex
is not implemented …"` (`include/complex.h`).
`tests/tests2/164_complex_unsupported.c` pins the diagnostics.

**Atomics.**  `_Atomic` as a qualifier/specifier and the GCC-style
`__atomic_load/store/exchange/compare_exchange/fetch_*` builtins are
implemented; `<stdatomic.h>` provides the C11 names (derived from
clang's header) and `lib/stdatomic.c` supplies the extern wrappers.
Lock-free operation depends on the target backend: x86, x86_64, arm,
arm64 and riscv64 have the needed primitives; other backends (`c67`)
have no atomic support.  `__atomic_*` arguments are restricted to
integer-sized (≤ 8 bytes, power of two) scalar or pointer targets, so
larger or non-power-of-two atomics are rejected at compile time.  Because
`__STDC_NO_ATOMICS__` is still defined, code that uses the macro to
decide whether `<stdatomic.h>` is usable will take the fallback path.

**Threads.**  `<threads.h>` is not provided and `__STDC_NO_THREADS__` is
`1`.  `_Thread_local` is supported where the object format and runtime
support TLS: ELF targets (with `TLS_FUNC`/`TLS_VAR`), except that TLS is
skipped on Mach-O, on arm, and on the BSDs in the test suite (see the
`SKIP` lists in `tests/tests2/Makefile`); Windows uses emutls-style
storage.  `__NO_TLS` is defined on FreeBSD.

**VLAs.**  Variable-length arrays are supported (including `sizeof`
side-effect semantics) and `__STDC_NO_VLA__` is **not** defined;
`tests/tests2/122_vla_reuse.c`, `123_vla_bug.c` and `tests/vla_test.c`
exercise them.  VLAs are an optional C11/C17 feature, so their absence
on a target is not a conformance failure.

**Unicode conversions.**  `__STDC_UTF_16__`/`__STDC_UTF_32__` are defined
on non-Windows hosts only; the actual `mbrtoc16`/`c16rtomb` functions
come from the system libc.

## 5. Tests

Build and run everything:

```sh
make -j2          # builds tcc, libtcc, libtcc1, the bcheck runtime
make test         # full suite (tests/, tests2/, pp/)
make test-c17     # only the C17 conformance subset
```

`make test` runs `tests/` (`hello-exe`, `hello-run`, `libtest`,
`libtest_mt`, `test3`, `abitest`, `asm-c-connect-test`, `vla_test-run`,
`memtest`, `dlltest`, `cross-test`, plus `btest`, `test1b` and `tccb`
when bounds checking is enabled), then `tests2/` and `pp/`.
`tests/tests2/Makefile` discovers every `??_*.c`/`???_*.c` and diffs the
output against the `.expect` file, honouring a per-target `SKIP` list.

The C17 suite is listed in `tests/Makefile` (`C17_TESTS`) and must stay in
sync with `tests/tests2/`; the target fails loudly if a listed test has
no `.c` file:

- `150_return_qualifiers`, `152_designator_chain`,
  `153_large_struct_args`, `158_const_member_assignment` — inherited C99
  features that the C17 series regressed-tests (qualified return types,
  nested designators, large struct argument ABI, assignment to const
  members).
- `151_atomic_header`, `171_atomic_qualifiers` — `<stdatomic.h>` names
  and `_Atomic` qualifier/specifier behaviour.
- `159_std_c17` — `-std=` spellings, `__STDC_VERSION__`, strict vs. GNU
  mode, last-option-wins.
- `161_compound_literal`, `162_inline` (two-file linkage test),
  `163_tgmath` (built with `-lm -std=c17`), `165_stdint_inttypes`,
  `166_stddef_stdbool` (`max_align_t` visible in C11/C17, not C99),
  `167_float_limits` (`<float.h>`/`<limits.h>`, also the freestanding
  fallback), `168_variadic_macros` (`__VA_ARGS__`, `#`/`##`,
  `-std=c17`), `169_enum_compat` (enumerator lists, trailing commas,
  enum/underlying-type compatibility).
- `164_complex_unsupported` — negative test: `_Complex` is an error.

Cross-compiler smoke tests build `tcctest.c` for the 21 targets in
`CROSS-TGTS` (`i386`, `i386-win32`, `i386-OpenBSD`, `x86_64`,
`x86_64-win32`, `x86_64-osx`, `x86_64-FreeBSD`, `x86_64-NetBSD`,
`x86_64-OpenBSD`, `arm-fpa`, `arm-eabihf`, `arm-NetBSD`, `arm-wince`,
`arm64`, `arm64-win32`, `arm64-osx`, `arm64-FreeBSD`, `arm64-NetBSD`,
`arm64-OpenBSD`, `riscv64`, `c67`) and is part of `make test` via
`cross-test`.  Tests that are not runnable on a given architecture are
removed through `SKIP` rather than silently passing.
