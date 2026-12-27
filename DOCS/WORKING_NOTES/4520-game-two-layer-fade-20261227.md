# Game two-layer fade renderer

[drawTwoLayerFade](../../conker/src/game/generated_215960.c#L1700) (`func_151ED09C`) now emits all 81 words and 13 relocation sites directly. This retires all 10 guard rows from [Note 2362](2362-game-two-layer-fade-graphics-match-20261113.md).

The SDK combine macro materializes the two command constants in retail order. DPRGBColor already masks the alpha field to eight bits. Dropping the redundant mask restores register allocation without changing the unsigned product or the signed shift. The first draw may change the global fade byte and return an overlapping buffer.

## Verification

Run `python3 -B scripts/verify-two-layer-fade.py` after building. Private and production runs checked the fresh IDO object against the production object, ELF and retail bytes at 0x21A54C. Each passed 320 model cases, 96 mode-17 caller cases and 96 fault prefixes. The historical harness uses the same raw object for its three comparison slots. Draw and finalizer calls are modeled. The native UBSan run passed 160 cases and seven negative controls at each of -O0, -O2 and -O3. The combine control now mutates the SDK argument. No hardware or gameplay test was run.

Focused Make preserved the complete 27-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,699 guard rows remain across 999 Game, 57 Init and one Debugger function.
