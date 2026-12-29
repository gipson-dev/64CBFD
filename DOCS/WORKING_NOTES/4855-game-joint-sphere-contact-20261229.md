# Game joint sphere contact

[queryJointSphereContact](../../conker/src/game/generated_AE1D0.c#L24) (func_15080D20) rejects distant actors before testing spheres attached to individual joints. The first hit returns the joint number plus one. The target can suppress the contact effect without changing the return value.

Compute the height-adjusted Y difference before X. The squared-distance calculation still adds X, Y and Z in the original order. This recovers 24 previously guarded words and introduces two register differences at zero-based words 71 and 164. Compared with [Note 3277](3277-game-joint-sphere-query-match-20261218.md), direct output improves from 114 to 136 of 219 words. The remaining 83 replacements include the existing adjustment of the high half of D_80086C60 from word 96 to word 92. The 208-byte frame and all 18 fitted bindings are preserved.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-joint-sphere-contact.py` in WSL after building US.

- The [verifier](../../scripts/verify-joint-sphere-contact.py) recompiles the owner and checks the raw digest, every guard and relocation, the entire linked slot at ROM 0xAE1D0 through 0xAE53C exclusive, and the call and delay slot at ROM 0xAEAD8.
- Raw IDO and retail agreed on results and helper traces over 128 cases each, reaching 212 of 219 words. Seven words handle conversion paths unavailable to the unsigned halfword inputs. The harness controls trigonometry, joint transforms and effect submission. The caller was checked statically.
- Native 32-bit O0, O2 and O3 matched the fixture results. Six O2 mutations were detected. Gameplay and hardware were not tested.
- The private four-function object and linked ELF matched production. Production preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions match. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
