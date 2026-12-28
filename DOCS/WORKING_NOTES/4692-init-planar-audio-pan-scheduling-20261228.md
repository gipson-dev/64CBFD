# Init planar audio pan scheduling - 2026-12-28

[encodePlanarAudioPan](../../conker/src/init_A420.c#L211) (func_1000B060) now emits all 83 instructions and five relocations directly from IDO. The last word of the 336-byte slot is zero alignment. This retires all 26 guards from [Note 608](608-init-planar-direction-encoder-match-20260930.md).

[The Game caller](../../conker/src/game/generated_1EF500.c#L48) supplies the X and Z components and a camera offset. Below or at the length threshold the lookup receives the length itself. Above it the input is normalized X. The encoder truncates the double-precision product to a 32-bit integer before folding the heading for positive Z. Unsigned camera addition preserves the low byte even at signed integer limits. Keeping the intermediate signed narrowing steps recovers the register schedule.

## Verification

- Run `python3 -B scripts/verify-planar-audio-pan-scheduling.py` with Unicorn, the production build and US image. It checks fresh IDO output against the fitted object and binds the relocations against the ELF. The full slot, caller, lookup and constants agree with the ROM.
- The caller window from 0x151C21C0 through the result store at 0x151C2250 passed 3,840 MIPS cases with the real signed lookup. Fifteen vectors cover axes, quadrants and the threshold with every camera byte. This does not exercise playback.
- Each SDK32 build at -O0, -O2 and -O3 passed 983,070 cases covering all signed halfword offsets and both signed 32-bit limits. Each detected an inclusive threshold and a missing rear flag.
- The two other raw functions retained their bytes and relocations against 55caaf48b. All 769 native aliases are distinct. Unrelated native return warnings and duplicate Make recipes remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
