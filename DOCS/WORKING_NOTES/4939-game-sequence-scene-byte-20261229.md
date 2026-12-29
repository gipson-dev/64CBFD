# Game sequence scene byte

[Sequence completion](../../conker/src/game/generated_49D30.c#L808) reads the requested scene from the unsigned byte D_800C35C3. Its only other assignment is the constant 0x25. A u8 local holds both values and promotes to the same argument on the call to func_1501D348. The saved scene remains a full word.

The compiler now matches 89 of 127 words directly, up from 74. Of the previous 53 guard offsets, 15 now match and 18 have updated compiler inputs. No new offsets are guarded. The frame remains 72 bytes.

## Verification

After building US, run `python3 -B scripts/verify-sequence-completion.py`. This recompiles the current owner, checks the proved compiler bytes and bindings, validates each of the 38 differences against the guard table, then compares the bound object, ELF and retail slot.

The [original qualification](2999-game-sequence-slot-completion-guarded-match-20261212.md) supplied the symbolic model and replay harness. Comparing the current compiler output against retail covered all 127 words on each side across 26 paths. Four paths where a callback changes a different scene to 0x25 read an undefined saved scene. Those paths have binary evidence only.

The replay used the new function in the frozen SDK owner for interface and native tests. The guest tests used the actual current owner object. They passed 1,408 cases and 864 caller cases. The 201 access cuts compare retail with fitted code. Native O0, O2 LTO and O3 LTO passed 12,672 calls combined. No hardware or gameplay run was performed.

All 56 neighboring functions, 1,475 production object hashes, ELF, map, binary and progress CSV remained unchanged. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Game has 68,702 guard rows. The project has 72,896 modifying rows and 2,851 checks.
