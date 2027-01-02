# Matrix batch loop registers

Starting from 2c018d884, compute count before increment at prepareBatch
in func_151897A4 (drawMatrixBatchWithOpacityRamp). Both are local integer
operations on captured unsigned bytes. Neither dereferences a pointer or
calls the renderer. The loop still fetches the current descriptor and
matrix pointer after each callback and restores opacity on the last
descriptor.

The raw 71-word body changes only at indices 37, 38, 52 and 54. IDO now
uses s5 for count and s6 for increment. The add and loop branch match
directly. The 12 remaining guards cover setup and its delay slot. The
frame is 104 bytes. All relocation bindings are unchanged. No new
guard-free credit.

## Checks

- Run `python3 -B scripts/verify-matrix-record-draw.py` in the configured
  WSL environment. The verifier checks the raw difference positions,
  fitted retail bytes and the dispatch table entry at ROM 0x232054.
- Passed 567 renderer cases, 3,200 native cases per profile at O0, O2 and
  O3 and 12 native controls. The expanded indirect dispatch check passed
  384 cases per stream, covering all 82 parent words. It checks argument
  extension, completed calls, provider observations, public memory and
  return values. This is modeled execution. Hardware was not tested.
- The private object, ELF and binary matched. Targeted production Make
  preserved 1,475 object hashes, ELF, map, binary and progress CSV.
  All 5,919 linked functions matched. The 67,108,864-byte US ROM retained
  SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The independent
  clean-build audit remains pending.

Private evidence is in conker/build/asm-5445-private.
