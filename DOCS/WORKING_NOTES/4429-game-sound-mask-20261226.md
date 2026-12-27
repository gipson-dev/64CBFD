# Random sound mask selection

playRandomMaskedSound (func_1509F354) now emits all 74 words, its 48-byte frame and four call relocations directly. [Note 2186](2186-game-sound-mask-selection-match-20261108.md) documented 31 former guards including two omitted masks.

The initial mask uses a right shift and both selection and consumption use left shifts. The MIPS instructions use the low five bits of the count. SOUND_SHIFT keeps this behavior explicit on portable builds. The function consumes a bit only on successful playback. The typed declaration preserves the seven O32 arguments and the signed distance halfword. The caller in the same object remains byte-identical.

## Verification

Run `python3 -B scripts/verify-sound-mask.py` under WSL with [tools 359a0d16](https://github.com/gipson-dev/64CBFD-Tools/commit/359a0d1636390f181dfc01761b08699172b9b232). The [verifier](../../scripts/verify-sound-mask.py) checks fresh compiler output, the linked function and the retail caller window and epilogue.

- All 74 guest words were visited across 2,214 cases including two divide traps and one bounded retry. The oracle checked 105 memory fault points and 288 caller cases. Helper responses were modeled.
- Each native SDK32 profile ran 2,180 returning cases at -O0, -O2 and -O3 with undefined behavior traps. All 15 mutation controls were detected. The historical source still passed its original 14 controls.
- The private 17-function object and independently linked ELF matched byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 89,899 guard rows cover 1,071 Game, 57 Init and one Debugger function.
