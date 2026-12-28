# Ground contact effect direct match - 2026-12-28

[updateGroundImpactBurstAndTrail](../../conker/src/game/ground_contact_effect.c#L19) (func_15192358) emits all 137 words after relocation with 25 binding sites and the original 144-byte frame. All 28 guards from the [earlier recovery](2947-game-ground-contact-effect-match-20261208.md) are retired.

## Compiler recovery

Declaring the motion pointer before the position and velocity vectors restores their stack offsets. IDO evaluates the inline draws in retail order. Native builds sequence the draws explicitly because C does not guarantee argument order. The eight floats starting at D_800A80FC are bound separately from the owner's switch table. Make checks all 32 bytes and the eight relocation pairs. The second draw adds a negative literal to preserve the original sign bit and add instruction.

## Verification

Run python3 -B scripts/verify-ground-contact-effect.py in WSL with tools ff3f79ae.

- All 221 callback cases passed, with coverage of all 137 instructions. The complete direct caller passed 132 cases and the registered dispatch window passed 66. The 48 connected cases exercised all 77 words of the two random generators and direction helper. Trigonometry, burst and trail providers remain modeled.
- The installed SDK32 source passed 103 cases each at -O0, -O2 and -O3 with six effective negative controls. Caller stack alias cases are MIPS only. No hardware or gameplay testing was performed.
- The seven other functions in the object retained their code and bindings. Production matched the predicted object and 1,474 unrelated object hashes. Two of 20,292 ELF symbols changed order. Symbol contents, other ELF data, map, binary and progress CSV stayed identical.
- All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The complete 67,108,864-byte US ROM reproduced with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

4,964 functions are guard-free. The remaining 82,431 rows cover 955 routines (899 Game, 55 Init and one Debugger).
