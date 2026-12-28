# Game cosine phase and sound direct match - 2026-12-28

[updateCosineMotionAndSound](../../conker/src/game/generated_137ED0.c#L62) (func_1510ADD8) emits all 66 words directly with the same 32-byte frame and 11 relocation bindings. This removes all nine guards from [Note 2093](2093-game-cosine-phase-sound-guarded-match-20261105.md).

Store the difference at +0x60 before replacing the current value. On the second crossing, read the full period once for both the comparison and subtraction, then clear the flag. This also preserves the period when its address overlaps the flag. No compiler options changed.

## Verification

Run [verify-cosine-phase-sound.py](../../scripts/verify-cosine-phase-sound.py) under WSL after building the US image.

- The fresh IDO body and relocations match the production object. All three neighbors retained their code and bindings. Nine GNU links exercised relocation carry boundaries.
- Guest testing reached every instruction over 1,800 cases per body. Additional checks covered 240 alias cases, 288 connected cases, 96 dispatch cases across both indirect callers and 86 fault prefixes. The lower audio provider was modeled.
- Native 32-bit testing passed 6,480 direct and 6,480 typed calls per profile at -O0, -O2 and -O3 with trapping UBSan. Ten native and eleven IDO mutations were detected. Native trigonometry was modeled with finite inputs. No hardware or gameplay test ran.
- Focused Make preserved all 1,475 production object hashes, the ELF and its 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,189 to 83,180 rows across 974 guarded functions (918 Game, 55 Init and one Debugger). Functions without guards rise to 4,328 of 5,246 Game (82.50%) and 4,945 of 5,919 overall (83.54%).
