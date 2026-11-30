TOP = ../..
include $(TOP)/Makefile
SRC = $(TOPSRC)/tests/tests2
VPATH = $(SRC)

TESTS = $(patsubst %.c,%.test,\
    $(sort $(notdir $(wildcard $(SRC)/??_*.c)))\
    $(sort $(notdir $(wildcard $(SRC)/???_*.c))))

# some tests do not pass on all platforms, remove them for now
SKIP = 34_array_assignment.test # array assignment is not in C standard
ifeq (-$(CONFIG_arm_eabi)-$(CONFIG_arm_vfp)-,-yes--)
 SKIP += 22_floating_point.test
endif
ifeq (,$(filter i386,$(ARCH)))
 SKIP += 98_al_ax_extend.test 99_fastcall.test
endif
ifeq (,$(filter i386 x86_64,$(ARCH)))
 SKIP += 85_asm-outside-function.test # x86 asm
 SKIP += 127_asm_goto.test    # hardcodes x86 asm
endif
ifeq ($(CONFIG_backtrace),no)
 SKIP += 113_btdll.test
 CONFIG_bcheck = no
# no bcheck without backtrace
endif
ifeq ($(CONFIG_bcheck),no)
 SKIP += 112_backtrace.test
 SKIP += 114_bound_signal.test
 SKIP += 115_bound_setjmp.test
 SKIP += 116_bound_setjmp2.test
 SKIP += 117_builtins.test
 SKIP += 126_bound_global.test
 SKIP += 132_bound_test.test
endif
ifeq ($(CONFIG_dll),no)
 SKIP += 113_btdll.test # no shared lib support yet
 SKIP += 148_linker_symbols.test
endif
ifeq (-$(findstring gcc,$(CC))-,--)
 SKIP += $(patsubst %.expect,%.test,$(GEN-ALWAYS))
endif
ifeq (-$(CONFIG_WIN32)-$(CONFIG_i386)$(CONFIG_arm)-,--yes-)
 SKIP += 95_bitfields%.test # type_align is different on 32bit-non-windows
endif
ifeq (-$(CONFIG_WIN32)-,-yes-)
 SKIP += 106_versym.test # No pthread support
 SKIP += 114_bound_signal.test # No pthread support
 SKIP += 117_builtins.test # win32 port doesn't define __builtins
 SKIP += 148_linker_symbols.test # ELF linker tests
endif
ifneq (,$(filter OpenBSD FreeBSD NetBSD DragonFly,$(TARGETOS)))
 SKIP += 106_versym.test # no pthread_condattr_setpshared
 SKIP += 114_bound_signal.test # libc problem signal/fork
 SKIP += 116_bound_setjmp2.test # No TLS_FUNC/TLS_VAR in bcheck.c
 SKIP += 144_tls.test 146_tls_extern.test # No tls support
endif
ifeq ($(CONFIG_OSX),yes)
 SKIP += 144_tls.test 146_tls_extern.test # TLS runtime not supported on Mach-O
 SKIP += 148_linker_symbols.test # ELF linker tests
endif
ifeq ($(CONFIG_pie),yes)
 SKIP += 148_linker_symbols.test # PIE executables do not use copy relocations
endif
ifeq (-$(ARCH)-,-arm-)
 SKIP += 144_tls.test 146_tls_extern.test # doesn't work currently
endif
ifneq (-$(ARCH)-,-arm64-)
 SKIP += 138_arm64_encoding.test
 SKIP += 139_arm64_errors.test
 SKIP += 140_arm64_extasm.test
endif
ifneq (-$(ARCH)-,-riscv64-)
 SKIP += 141_riscv_asm.test # riscv64 asm
endif
ifneq (-$(ARCH)-$(CONFIG_WIN32)-,-arm64-yes-)
 SKIP += 145_winarm64_interlocked.test
endif

# Some tests might need arguments
ARGS =
31_args.test : ARGS = arg1 arg2 arg3 arg4 arg5
46_grep.test : ARGS = '[^* ]*[:a:d: ]+\:\*-/: $$' $(SRC)/46_grep.c

# And some tests don't test the right thing with -run
NORUN =
42_function_pointer.test : NORUN = true
# riscv64 asm tests validate encoding, raw regs may crash at runtime

# Some tests might need different flags
FLAGS =
76_dollars_in_identifiers.test : FLAGS += -fdollars-in-identifiers
ifneq (-$(CONFIG_WIN32)-,-yes-)
22_floating_point.test: FLAGS += -lm
24_math_library.test: FLAGS += -lm
163_tgmath.test: FLAGS += -lm -std=c17
endif

# These tests run several snippets from the same file one by one
60_errors_and_warnings.test : FLAGS += -dt
96_nodata_wanted.test : FLAGS += -dt
139_arm64_errors.test : FLAGS += -dt
158_const_member_assignment.test : FLAGS += -dt
156_typeof_unqual.test : FLAGS += -Wall -Werror
156_typeof_unqual.test : GEN = $(GEN-TCC)
# tests TCC's own <tgmath.h>; also needs -lm after the source file
163_tgmath.test : GEN = $(GEN-TCC)

GEN-ALWAYS =
# GEN-ALWAYS += 95_bitfields.expect # does not work

# using the ms compiler for the really ms-compatible bitfields
95_bitfields_ms.test : GEN = $(GEN-MSC)

# this test compiles/links two files:
104_inline.test : FLAGS += $(subst 104,104+,$1)
104_inline.test : GEN = $(GEN-TCC)

# C17 6.7.4 inline linkage: also compiles/links two files
162_inline.test : FLAGS += $(subst 162,162+,$1)
162_inline.test : GEN = $(GEN-TCC)

# this test needs two files, and we want to invoke the linker
120_alias.test : FLAGS += $(subst 120,120+,$1)
120_alias.test : GEN = $(GEN-TCC)
120_alias.test : NORUN = true

# this test needs pthread
106_versym.test: FLAGS += -pthread
106_versym.test: NORUN = true

# constructor/destructor
108_constructor.test: NORUN = true

112_backtrace.test: FLAGS += -dt -b
112_backtrace.test 113_btdll.test 126_bound_global.test: FILTER += \
    -e 's;[0-9A-Fa-fx]\{5,\};........;g' \
    -e 's;0x[0-9A-Fa-f]\{1,\};0x?;g'

# this test creates two DLLs and an EXE
113_btdll.test: T1 = \
    $(TCC) -bt $1 -shared -D DLL=1 -o a1$(DLLSUF) && \
    $(TCC) -bt $1 -shared -D DLL=2 -o a2$(DLLSUF) && \
    $(TCC) -bt $1 a1$(DLLSUF) a2$(DLLSUF) -Wl,-rpath=. -o $*.exe && \
    ./$*.exe

114_bound_signal.test: FLAGS += -b
114_bound_signal.test: NORUN = true # tcc -run does not support fork and -b and SELINUX
115_bound_setjmp.test: FLAGS += -b
116_bound_setjmp2.test: FLAGS += -b
117_builtins.test: T1 = ( $(TCC) -run $1 && $(TCC) -b -run $1 )
ifneq ($(CONFIG_bcheck),no)
121_struct_return.test: FLAGS += -b
122_vla_reuse.test: FLAGS += -b
endif
125_atomic_misc.test: FLAGS += -dt
124_atomic_counter.test: FLAGS += -pthread
126_bound_global.test: FLAGS += -b
126_bound_global.test: NORUN = true
128_run_atexit.test: FLAGS += -dt
132_bound_test.test: FLAGS += -b
140_arm64_extasm.test: GEN = $(GEN-TCC)
141_riscv_asm.test: GEN = $(GEN-TCC)

# TLS needs executable and pthread, not -run
144_tls.test: FLAGS += -pthread
144_tls.test: NORUN = true

# Verify that undefined TLS symbols in TCC objects work with the system linker.
# (note: '$*' is '146_tls_extern' here)
146_tls_extern.test: T1 = \
	$(TCC) -c $1 -o $*-main.o && \
	$(TCC) -c $1 -DDEFS -o $*-defs.o && \
	$(CC) -no-pie -Wl,-z,noexecstack $*-main.o $*-defs.o -o $*.exe && \
	./$*.exe
ifeq (-$(CONFIG_WIN32)-,-yes-)
146_tls_extern.test : CC=$(TCC)
endif

# Check the -std= selection of __STDC_VERSION__ and __STRICT_ANSI__; one run
# per spelling.  Strict ISO spellings must define __STRICT_ANSI__, the default
# and the gnu spellings must not; STRICT tells the test which is expected.
159_std_c17.test: T1 = \
	{ for M in default c99 gnu99 iso9899:1999 c11 gnu11 iso9899:2011 \
	         c17 gnu17 c18 gnu18 iso9899:2017 iso9899:2018; do \
	  case $$M in \
	    default) F=; S=0;; \
	    gnu*) F=-std=$$M; S=0;; \
	    *) F=-std=$$M; S=1;; \
	  esac; \
	  case $$M in \
	    default|c99|gnu99|iso9899:1999) E=199901;; \
	    c11|gnu11|iso9899:2011) E=201112;; \
	    *) E=201710;; \
	  esac; \
	  $(TCC) $$F -DEXPECT=$${E} -DSTRICT=$${S} -DMODE=$$M $1 \
	    -o $*.exe && ./$*.exe || exit 1; \
	done && \
	for P in "c17 c99" "c17 c11" "c11 c17" "gnu17 gnu11" \
	         "iso9899:2017 iso9899:1999" "c17 c17" "c99 gnu17" \
	         "c17 gnu99" "c11 gnu17" "gnu17 c17" "gnu99 c11"; do \
	  set -- $$P; L=$$2; \
	  case $$L in \
	    c99|gnu99|iso9899:1999) E=199901;; \
	    c11|gnu11|iso9899:2011) E=201112;; \
	    *) E=201710;; \
	  esac; \
	  case $$L in \
	    gnu*) S=0;; \
	    *) S=1;; \
	  esac; \
	  $(TCC) -std=$$1 -std=$$L -DEXPECT=$${E} -DSTRICT=$${S} \
	    -DMODE="$$1+$$2" $1 -o $*.exe && ./$*.exe || exit 1; \
	done && \
	for M in c11 gnu11 c17 gnu17; do \
	  printf 'int f(int x){switch(x){case 1 ... 2: return 1;}return 0;}\n' \
	    > gnu-$$M.c; \
	  if $(TCC) -std=$$M -c gnu-$$M.c -o gnu-$$M.o 2>/dev/null; then \
	    R=on; \
	  else \
	    R=off; \
	  fi; \
	  rm -f gnu-$$M.c gnu-$$M.o; \
	  echo "$$M: GNU extensions $$R"; \
	done; }

# The default GEN-CC rule cannot compile this file: it needs -DEXPECT/-DMODE.
159_std_c17.test: GEN = $(GEN-TCC)

# <stddef.h> max_align_t and <stdbool.h>: run the full test under -std=c17 and
# -std=c11, then check that <stdbool.h> also works under -std=c99 while
# max_align_t (a C11 addition, 7.19p2) is not exposed there.  The whole
# recipe is wrapped in { ...; } so that all stages feed the .output file.
166_stddef_stdbool.test: T1 = { \
	$(TCC) -std=c17 -DEXPECT_STDC=201710L $1 -o $*.exe && ./$*.exe && \
	echo "--- c11 ---" && \
	$(TCC) -std=c11 -DEXPECT_STDC=201112L $1 -o $*.exe && ./$*.exe && \
	echo "--- c99 ---" && \
	$(TCC) -std=c99 -DEXPECT_STDC=199901L -DONLY_STDBOOL $1 \
	  -o $*.exe && ./$*.exe && \
	echo "--- c99 max_align_t ---" && \
	if $(TCC) -std=c99 -DCHECK_C99_MAX_ALIGN -c $1 -o $*.o 2>/dev/null; then \
	  echo "max_align_t visible in c99"; rm -f $*.exe $*.o; exit 1; \
	else \
	  echo "max_align_t not visible in c99"; rm -f $*.exe $*.o; \
	fi && \
	echo "--- c89 max_align_t ---" && \
	if $(TCC) -std=c89 -DCHECK_C89_MAX_ALIGN -c $1 -o $*.o 2>/dev/null; then \
	  echo "max_align_t visible in c89"; rm -f $*.exe $*.o; exit 1; \
	else \
	  echo "max_align_t not visible in c89"; rm -f $*.exe $*.o; \
	fi && \
	echo "--- c89 warning-free ---" && \
	if $(TCC) -std=c89 -Wall -Werror -DCHECK_C89_STDBOOL -c $1 \
	     -o $*.o 2>/dev/null; then \
	  echo "stddef.h/stdbool.h clean in c89"; rm -f $*.o; \
	else \
	  echo "stddef.h/stdbool.h warn in c89"; rm -f $*.o; exit 1; \
	fi && \
	echo "--- strict ISO namespace ---" && \
	$(TCC) -std=c17 -DCHECK_STRICT_NS -c $1 -o $*.o \
	  && echo "stddef.h strict namespace OK" && rm -f $*.o && \
	echo "--- strict ISO namespace, GNU names ---" && \
	if $(TCC) -std=c17 -DCHECK_STRICT_NS -DUSE_GNU_NAMES -c $1 \
	     -o $*.o 2>/dev/null; then \
	  echo "ssize_t/intptr_t/uintptr_t visible in strict c17"; \
	  rm -f $*.o; exit 1; \
	else \
	  echo "ssize_t/intptr_t/uintptr_t hidden in strict c17"; \
	  rm -f $*.o; \
	fi && \
	echo "--- gnu17 namespace ---" && \
	$(TCC) -std=gnu17 -DCHECK_STRICT_NS -c $1 -o $*.o \
	  && echo "GNU names visible in gnu17" && rm -f $*.o; }

166_stddef_stdbool.test: GEN = $(GEN-TCC)

# <float.h>/<limits.h>: run the full check under -std=c17 (C11/C17 macros
# are only visible there), then compile the freestanding fallback definitions
# of include/limits.h with no C library at all (-nostdinc).
167_float_limits.test: FLAGS += -std=c17
167_float_limits.test: GEN = $(GEN-TCC)
167_float_limits.test: T1 = { \
	$(TCC) $(FLAGS) $1 -o $*.exe && ./$*.exe && \
	echo "--- unsigned char ---" && \
	$(TCC) $(FLAGS) -funsigned-char -DEXPECT_UNSIGNED_CHAR $1 \
	  -o $*.exe && ./$*.exe && \
	echo "--- freestanding fallback (no C library) ---" && \
	$(TCC) -std=c17 -nostdinc -I$(TOP)/include -DFALLBACK_ONLY -c $1 \
	  -o $*.o && echo "fallback limits.h/float.h OK" && \
	echo "--- freestanding, unsigned char ---" && \
	$(TCC) -std=c17 -nostdinc -I$(TOP)/include -DFALLBACK_ONLY \
	  -funsigned-char -DEXPECT_UNSIGNED_CHAR -c $1 -o $*.o \
	  && echo "fallback limits.h/float.h OK (-funsigned-char)"; \
	rm -f $*.exe $*.o; }

# Check ELF linker symbols
148_linker_symbols.test: T1 = \
	for T in 1 2 3 4 5 6; do \
	  echo; echo "--- TEST $$T ---"; F=$*-$$T; \
	  $(TCC) $1 -DTEST=$$T+100 -c -fcommon -o $$F.o && \
	  $(TCC) $1 -DTEST=$$T+200 -shared -o $$F.so -fPIC && \
	  $(TCC) $1 -DTEST=$$T -Wl,-rpath=. -o $$F.exe $$F.o $$F.so -no-pie && \
	  ./$$F.exe; \
	done
148_linker_symbols.test: GEN=$(T1)

# Filter source directory in warnings/errors (out-of-tree builds)
FILTER = 2>&1 | sed -e 's,$(SRC)/,,g'

all test tests2.all: $(filter-out $(SKIP),$(TESTS))
	@$(MAKE) clean --no-print-directory -s

# The C17 conformance suite.  The list of .test targets lives in tests/Makefile
# and is passed in by 'make test-c17' from there; like 'all' this honours SKIP,
# so tests that cannot run on this target are not forced.
C17_RUN = $(filter-out $(SKIP),$(C17_TESTS_D))

test-c17:
	@test -n "$(C17_TESTS_D)" || \
	  { echo "error: C17_TESTS_D is empty, run 'make test-c17' from the top"; \
	    exit 1; }
	@test -n "$(C17_RUN)" || \
	  { echo "error: every C17 test is skipped on this target"; exit 1; }
	@rm -f $(C17_RUN:.test=.output) $(C17_RUN:.test=.exe)
	@$(MAKE) --no-print-directory $(C17_RUN)

.PHONY: test-c17

%.test: %.c %.expect
	@echo Test: $*...
	@$(call T1,$<) $(T3)

T1 = $(TCC) $(FLAGS) $(T2) $(ARGS)
T2 = $(if $(NORUN),$1 -o $*.exe && ./$*.exe,-run $1)
T3 = $(FILTER) >$*.output 2>&1 || true \
     && diff -Nbu $(filter %.expect,$^) $*.output \
     && rm -f $*.output $(filter $*.expect,$(GEN-ALWAYS))

# run single test and update .expect file, e.g. "make tests2.37+"
tests2.%+:
	@$(MAKE) $(call F2,$(call F1,$*)) --no-print-directory

# just run tcc to see the output, e.g. "make tests2.37-"
tests2.%-:
	@$(MAKE) $(call F1,$*) T3= --no-print-directory

# run single test, e.g. "make tests2.37"
tests2.%:
	@$(MAKE) $(call F1,$*) --no-print-directory

F1 = $(or $(filter $1_%,$(TESTS)),$1_???.test)
F2 = $1 UPDATE="$(patsubst %.test,%.expect,$1)"

# automatically generate .expect files with gcc:
%.expect :
	@echo Generating: $@
	@$(call GEN,$(SRC)/$*.c) $(FILTER) >$@ 2>&1
	@rm -f *.exe *.obj *.pdb

# using TCC for .expect if -dt in FLAGS
GEN = $(if $(filter -dt -bt -b,$(FLAGS)),$(GEN-TCC),$(GEN-CC))
GEN-CC = $(CC) -w -std=gnu99 $(FLAGS) $1 -o $*.exe && ./$*.exe $(ARGS)
GEN-TCC = $(T1)
GEN-MSC = $(MS-CC) $1 && ./$*.exe
MS-CC = cl

# tell make not to delete
.PRECIOUS: %.expect

# force .expect generation for these files
$(sort $(GEN-ALWAYS) $(UPDATE)) : force
force:

clean :
	rm -f fred.txt *.output *.o *.a *.exe *.dll *.so *.def $(GEN-ALWAYS)
164_complex_unsupported.test: T1 = \
	$(TCC) -std=c17 $1 -o $*.exe && ./$*.exe && \
	echo "--- _Complex ---" && $(TCC) -std=c17 -DERR_COMPLEX -c $1 -o $*.o ; \
	echo "--- _Imaginary ---" && $(TCC) -std=c17 -DERR_IMAGINARY -c $1 -o $*.o ; \
	echo "--- complex.h ---" && $(TCC) -std=c17 -DERR_HEADER -c $1 -o $*.o ; \
	echo "--- c11 ---" && $(TCC) -std=c11 $1 -o $*.exe && ./$*.exe ; true

164_complex_unsupported.test: GEN = $(GEN-TCC)
