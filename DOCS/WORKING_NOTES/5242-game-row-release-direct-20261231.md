# Direct Game row release routines - 2026-12-31

| Function | Retail words | Guards removed | Ordered relocations |
| --- | ---: | ---: | ---: |
| [releaseEffectSlotsByHandle](../../conker/src/game/generated_1104D0.c#L191) (func_150E35DC) | 56 | 2 | 11 |
| [releaseRecordsForOwner](../../conker/src/game/generated_1B8F40.c#L107) (func_1518BBF4) | 55 | 3 | 9 |

Both routines advance the local row index before decrementing the
shared traversal depth. The explicit jump to nextRow ends the block
after the depth store. IDO now emits the retail branch-likely and
preloads depth in the delay slot only when another row remains.
No word insertion or replacement remains. The build still preserves
the original HI16/LO16 relocation order.

## Verification

- Both raw bodies and ordered relocation lists equal the fitted
  versions. Both frames remain 48 bytes. The 12 and eight neighboring
  definitions retained their code and bindings, and both complete
  fitted objects match the baseline.
- The [effect slot checks](../../scripts/verify-game-effect-slot-release.py)
  covered 24,576 guest cases and 9,216 native cases per profile.
- The [owner checks](../../scripts/verify-game-owner-row-cleanup.py)
  covered 17,292 guest cases across three layouts, 60 cyclic cases,
  157 caller cases, 484 helper cases and 2,892 native cases per profile.
  Both native suites ran at -O0, -O2 and -O3. Guest tests model helper
  effects. No gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,888 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,532 modifying
guards and 2,704 checks. No assembly classification changed.
