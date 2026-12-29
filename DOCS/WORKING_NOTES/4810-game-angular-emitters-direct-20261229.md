# Game angular emitters

| Function | Words emitted directly | Relocation sites | Frame | Guards removed |
| --- | ---: | ---: | ---: | ---: |
| [emitAngularParticle](../../conker/src/game/generated_DFBF0.c#L309) (func_150B2EB4) | 181 / 181 | 20 | 192 bytes | 29 |
| [emitTunedAngularParticle](../../conker/src/game/generated_DFBF0.c#L377) (func_150B3188) | 329 / 329 | 70 | 248 bytes | 32 |

Both emitters truncate their floating-point yaw and pitch offsets to s32 and narrow to s16 before applying the angle bias. The subsequent angle lookups consume the low byte, which the intermediate conversion preserves. IDO now assigns the retail temporary registers in both functions. The compiler profile, descriptor layout and callback signatures are unchanged.

## Verification

After a US build, run `python3 -B scripts/verify-angular-emitters.py` in WSL. The [verifier](../../scripts/verify-angular-emitters.py) compiles the owner once, compares each raw body and its relocations with the fitted object, binds the code and checks both linked slots and registry entries against the prepared image.

The [angular](2695-game-angular-extended-emitter-match-20261125.md) and [tuned](2696-game-tuned-extended-emitter-match-20261125.md) test harnesses were replayed locally with the current source, raw compiler output, fitted object, previous fitted object and original reference. The caller tests used the archived caller context. The two registry pointers were separately verified in the production ELF at 0x8008AA24 and 0x8008AA28.

- 656 angular and 914 tuned guest cases covered every instruction, all heading and slot bytes and four rounding modes.
- Each emitter passed 384 cases with the four original parent routines.
- The native 32-bit tests passed 640 angular and 898 tuned cases per profile at -O0, -O2 and -O3. Native tests exclude undefined float conversions and unspecified descriptor padding. Backend behavior is modeled. No gameplay test was performed.

Independent fitting reproduced the entire six-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
