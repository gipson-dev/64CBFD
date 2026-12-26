# Elevated actor bursts

Actor ID 74 in `func_1507D754` invokes `emitElevatedActorBursts` (`func_150F1D10`) with channel 255 and context 1. The effect uses a shared origin raised by 20 and submits sound, point and model requests.

The radius spans 200 through 255. Naming those bounds in the call block and allowing IDO to evaluate the scale argument inline restores the original stack slot at +0x58. This removes [both spill guards](3043-game-elevated-effect-bursts-match-20261214.md) at +0x164 and +0x168. IDO emits the float draw before the unsigned radius draw. Other compilers keep the explicit scale temporary because C leaves argument evaluation order unspecified.

## Verification

- `python3 -B scripts/verify-elevated-actor-bursts.py` checks all 248 raw words and 35 relocation sites. Only the two spill offsets changed in the compact object. Its other functions, symbols and relocations stayed unchanged.
- Unicorn ran 80 direct cases including null inputs and 40 through the actor dispatcher. Controlled providers checked the order of all 11 calls, burst parameters, sound selection, elevated coordinates and request routing.
- Native 32-bit tests ran 4,096 bursts plus a null case at each of -O0, -O2 and -O3. A provider changed the origin to check later consumers. Four negative controls changed the minimum radius, range, elevation and scale multiplier.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 4,002 of 5,246 direct matches (76.29%). Overall, 4,604 of 5,919 match directly (77.78%). The remaining 1,315 guarded functions use 93,105 rows.
