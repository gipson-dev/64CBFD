# Staged coordinate division ? 2026-12-31

[updateStagedCoordinates](../../conker/src/game/generated_142560.c#L3792)
(func_1511F4D0) updates four adjacent records. An IDO-only label separates
the last quotient calculation from the horizontal coordinate stores.
The compiler now emits the retail nop at word 116 and mflo at word 119.
That brings the direct count to 91 of 166 words. Eight existing guards
have revised expected instructions. All replacement words and four
relocation bindings remain unchanged.

## Verification

- The selected profile retained the 40-byte frame and 664-byte slot.
  The alternate paired profile shortened its unused copy by eight bytes.
  Only func_1511B51C is selected from that profile. All 79 neighboring
  functions retained their instructions and bindings in both profiles.
  The combined object matches the baseline.
- The [callback check](../../scripts/verify-staged-coordinate-transition.py)
  verifies slot 64, the 75 remaining guards and all 32 symbolic paths.
  The guest model passed 1,408 cases and visited 153 words in each stream.
  It checks ordered floating-point operations, public state, saved registers
  and HI/LO. The proof assumes a separate private frame and makes no claim
  about fault timing or all volatile registers.
- The SDK32 harness ran 1,180 finite input cases through two call paths
  at -O0, -O2, -O3 and -O2 with LTO. All 9,440 executions matched. Five
  deliberate source mutations were detected. No hardware or gameplay test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,984 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,628 modifying
guards and 2,704 checks. No assembly classification changed.
