# Attachment emitter slot walk ? 2026-12-31

[updateBoneAttachmentEmitter](../../conker/src/game/generated_1BA1D0.c#L2068)
(func_15190898) now uses choice for the random walk through free slots
and anchorIndex for the selected slot's bone lookup. The spawn path
reuses the child pointer after the earlier detachment loop has finished.
The new child is assigned before use. The random draws and failure path
retain their original order.

Compared with [Note 5203](5203-game-attachment-velocity-20261231.md),
IDO now emits 359 of 449 words directly. The only changes in the primary
compiler output were register fields at words 250, 251, 255, 257, 260
and 261. All six match retail. The 90 remaining ledger entries are
unchanged. The 392-byte frame, stack slots and 36 relocations are intact.

## Verification

- All three compilation profiles preserved the 60 neighboring routines
  and data sections. The combined object matches the baseline.
- The [emitter check](../../scripts/verify-bone-attachment-emitter.py)
  requires these six words to stay guard-free. It compared 1,024 raw
  guest cases with retail across eight modeled helpers and checked
  the native implementation at -O0, -O2 and -O3 on the same vectors.
  The linked spawn, detach and expiry test passed. No live gameplay
  or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,993 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,637 modifying
guards and 2,704 checks. No assembly classification changed.
