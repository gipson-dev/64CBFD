# Chain matrices and timed fade

Both routines use a second IDO compilation with `-Wo,-nordstore`. Only
the two named functions select that output. The six other functions in
the primary objects retained their unmodified compiler bytes and bindings.

| Routine | Guards before | Guards after | Direct words | Relocation sites |
| --- | ---: | ---: | ---: | ---: |
| [buildChainSegmentMatrices](../../conker/src/game/generated_68C70.c#L390) | 68 | 51 | 174 / 225 | 5 |
| [updateTimedEffectFade](../../conker/src/game/generated_111670.c#L68) | 43 | 30 | 52 / 82 | 4 |

## Matrix chain

`func_1503CB98` (Note 3235) passes the squared length directly to
`sqrtf` with the original grouping. A spare float preserves the 376-byte
frame layout. IDO now computes the sample pointer in the branch delay
slot. The [matrix test](../../tools/tests/test_game_chain_matrices.py)
derives the remaining register changes and three translation pointer
moves independently. The alignment word is still zero.

Private replay started at the call at 0x1503CB70. All 128 cases agreed
across retail, primary, paired, fitted and linked streams with modeled
helpers. Each stream covered all 225 executable words. Native C passed
128 cases per profile and rejected six mutations at -O2.

## Timed fade

`func_150E4CBC` (Notes 2295 and 5064) moves the folded jump to the
intensity update. The primary compile takes 83 words. The paired build
fits 82 and preserves the store before the age reload. The
[profile test](../../tools/tests/test_game_paired_schedules.py)
compares both outputs and exercises every selected instruction.

The timed callback passed 600 guest cases and 1,200 cases across two
dispatcher windows. Native C passed 600 cases and ten negative controls
per profile. Both native suites ran at -O0, -O2 and -O3. Gameplay and
hardware were not tested.

## Production checks

Tools 8d82b733 passed eight tests including the prior angular channel
and quad profiles. The complete fitted objects, all 1,475 production
object hashes, ELF, map, binary and progress CSV remained identical.
All 5,919 converted functions matched with zero drift. The 67,108,864-byte
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
Native names, Debugger floating-point checks and assembly retention passed.
