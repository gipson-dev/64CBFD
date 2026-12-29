# Game linked effect constructor

[createLinkedEffect](../../conker/src/game/generated_1FA770.c#L124) (func_151CD4C0) now emits all 109 words and eight relocation sites directly. Its [event caller](../../conker/src/game/generated_1FA770.c#L106) passes a read-only source record with five signed halfwords. Using the typed parameter directly eliminates a local pointer and restores the 184-byte frame. The request uses the source height offset. The payload captures the original Y coordinate before scaling width and clearing the adjacent fields at +0x08 and +0x0C. This order recovered the floating-point register allocation and stores. All 85 modifying rows are gone.

## Verification

Run these checks under WSL after building US.

- `python3 -B scripts/verify-linked-effect-constructor.py` checks the IDO object, fitted slot, linked ELF and retail bytes. All 109 instructions ran across 672 guest cases with the original factory and copy code. The lower allocation and zeroing calls were modeled. Native O0, O2 and O3 each passed 672 cases and the O2 controls detected four mutations. Native tests check initialized fields. Hardware and gameplay were not exercised.
- `python3 -B scripts/verify-linked-effect-motion-camera.py` checks the caller's 61 direct instructions. The event tests passed 336 cases per image and 4,096 per native profile, including source replacement during creation.
- `python3 -B scripts/verify-debugger-float.py` passed 6,144 cases per stream. Both partial guard removals still failed their respective controls.

The independent 52-function object including three companion units matched the baseline. The independent ELF and production Make output preserved all 1,475 object hashes, ELF, map, extracted binary and progress. The assembly inventory passed. All 5,919 converted functions match with zero drift. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
