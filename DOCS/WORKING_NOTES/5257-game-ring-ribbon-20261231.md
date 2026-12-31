# Camera-facing ring ribbon scheduling - 2026-12-31

[drawCameraFacingRingRibbon](../../conker/src/game/generated_1D0840.c#L345)
(func_151A3BE4) reuses dx for segment scale after all three cross product
components have consumed the direction. Each loop iteration reassigns dx
before reading it. The zero-length path still clears all three normals.
Direct matches rose from 406 to 426 of 619 words, leaving 193 guards.

## Verification

- The 296-byte frame, 14 relocation sites, eight direct calls, 22
  neighboring definitions and data sections were checked. The fitted
  object stayed byte-identical.
- The [guest oracle](../../tools/tests/game_ribbon_renderer_151a3be4_oracle.py)
  ran 1,052 cases each on retail, prior raw, candidate raw and fitted code.
  Memory, calls, return values, private pointer locations and floating-point
  operation order agreed. All four streams visited 618 words. Word 199
  duplicates the load at 170. The branch at 169 executes 170 and jumps
  to 200 when taken. Otherwise word 197 branches past 199 after its delay
  slot. No direct branch targeted 199.
- The [native fixture](../../tools/tests/game_ribbon_renderer_151a3be4_native.py)
  passed 992 cases each at -O0 and -O2 and rejected 13 deliberate faults.
  No hardware or live rendering test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,701 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,345 modifying
guards and 2,704 checks. No assembly classification changed.
