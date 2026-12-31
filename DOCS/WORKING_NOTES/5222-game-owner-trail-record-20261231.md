# Owner trail record direct match ? 2026-12-31

[createOwnerTrailRecord](../../conker/src/game/generated_1DD500.c#L241)
(func_151B09BC) now emits all 115 retail words directly. The constructor
captures the owner's identity before clearing the floating-point field.
Moving the first integer clear ahead of the IDO-only label also allows
the old jump to be removed. The remaining nine integer clears follow
the label. All five word guards are gone.

## Verification

- Both owner compilation profiles kept all 15 neighbors and data sections.
  The primary object preserves the 224-byte frame and six relocations.
  The final object is identical to the baseline.
- [The constructor check](../../scripts/verify-owner-record.py) now rejects
  any ledger entry for this function and requires raw, fitted and retail
  instructions to agree after binding. The symbolic proof covered 38 paths.
  The original unreachable constant at word 38 is preserved.
- Guest runs covered all 114 reachable words in 928 cases per stream.
  Three caller sites passed 104 cases each. The site at 0x15194794 models
  the preceding emitter. Native checks passed 928 cases at -O0, -O2 and
  -O3 and detected nine deliberate mutations. The checks exclude six
  unspecified padding bytes in the native payload.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  The actor trail, native names, guard counts, Debugger floating-point
  and assembly retention checks passed. No live gameplay test ran.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game now has 4,502 guard-free functions and 744 guarded functions,
with 59,026 modifying guards and 2,673 checks. The project has 5,128
guard-free functions and 791 guarded functions, with 65,670 modifying
guards and 2,704 checks. No assembly classification changed.
