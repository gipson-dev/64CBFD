# Fixed identity matrix - 2027-01-02

[buildFixedIdentityMatrix](../../conker/src/game_D5030.c#L9)
(func_150A7B80) matches all 14 instructions and both trailing alignment
words in the 64-byte slot at ROM offset 0xD5030. IDO combines the four
integer diagonal components in t0. Eight doubleword clears precede the
four halfword stores at offsets 0, 10, 20 and 30. All five guard rows
are gone. Game reaches 4,563 guard-free functions and 134 additional
functions are needed to reach 90% overall.

The single-function [Make target](../../conker/Makefile#L814) keeps its
MIPS III o32 profile and adds -Wo,-nordstore. The separate scale values
and homogeneous component all feed real stores. No unused copies, labels,
handwritten instructions or replacement assembly are needed. This is a
reproducing profile. The original build flags remain unknown.

## Verification

Run these checks from the project root in the Linux verification environment.

    python3 -B scripts/verify-matrix-leaves.py
    python3 -B -m unittest -v tools.tests.test_game_view_matrices

The [matrix verifier](../../scripts/verify-matrix-leaves.py) now obtains
the compile command from Make and checks raw fixed identity bytes against
both the reference and linked slots. The 256 guest runs matched all store
traces. The 32-bit native fixture checked all 256 initial byte patterns
at O0, O2 and O3 including both surrounding canaries. The separate floating
translation routine still needs five guards and passed its 256 trace cases.

The caller fixture used an obsolete declaration marker. It now reads the
shared ViewDrawItem151135C4 declaration separately from the matrix routine.
Both caller tests passed with their existing 128 scenarios. The caller
models the identity helper as an event. The leaf tests check its writes.
No live rendering was tested.

The Init framebuffer clear still requires seven guards. Separating loop
cursors and varying the position of the null test did not improve it.

The private link reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
