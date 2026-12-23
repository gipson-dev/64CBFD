# Game box hit coordinates - 2026-12-23

Keep func_1505C7D8 in assembly. Its 531 words include a path where an earlier scan can affect the next effect position. The scanner returns an s32 hit mask and takes a struct127 pointer and an s32 slot. The temporary actor in slot 25 forwards the mask. The ride caller discards it.

## How to reproduce

Run `python3 -B scripts/verify-1505c7d8-hit-coordinates.py` from the repository root with Unicorn installed and both decompressed US images present. The test checks the six direct JAL addresses and starts execution at each call with prepared registers and synthetic actor records. It includes the delay slot that stores the temporary actor's 0.5 Y scale.

- With bit 0x80 clear at record offset 0x24, the round scan calls func_1505A184 and writes X and Z at sp+0x15C and sp+0x154.
- With that bit set, the box path reads both slots without writing them. Y still comes from the current scan. Changing either incoming coordinate changes the corresponding value at D_800CC2C0 through D_800CC2C8.
- The test varies X and Z independently, both by direct setup and by running a preceding round scan with no active target at the same stack depth. Group 30 returns zero with the stack restored. Group 5 reaches func_150C04C0 with variant 0x16 and the same coordinates in its position argument.

Each image passed 144 cases. This establishes the dependency under the test inputs. Whether actual gameplay reaches these box records remains open. Before conversion, establish the reachable records or model the incoming stack values explicitly. Zero initialization would change these results and uninitialized C locals would give the compiler undefined behavior.

## Production checks

Both caller objects rebuilt. All 1,475 objects, the map, ELF, progress files and patch CSV were unchanged byte for byte. The Game data check passed for 189,088 bytes. All 5,851 converted functions still match. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory retains 200 assembly slots totaling 160,416 bytes. Of those, 63 frames remain for caller and ABI review. No conversion credit or guard changes.
