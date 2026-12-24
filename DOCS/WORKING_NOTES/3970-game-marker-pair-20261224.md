# Marker pair submission - 2026-12-24

Converted func_151C9F38 in conker/src/game/generated_1F4650.c. The caller func_151C9BA0 submits modes 1, 2, 3 and 0 at 0x151C9C4C, 0x151C9C7C, 0x151C9D6C and 0x151C9DAC. The suite dispatcher func_151C9DE8 submits mode 4 at 0x151C9E24. Both local declarations now use a byte for mode, matching the low-byte loads from the saved second argument. The signed kind and fifth argument selector retain their original widths.

The routine first requests an animated marker using update slot 8, then requests a larger backing sprite using slot 0 even when the first allocation fails. Successful requests copy 88 bytes at resource offset 0x70. The producer leaves some state fields untouched. See [Note 3744](3744-game-marker-tint-20261222.md) for the tint callback.

## Verification

- IDO reproduced all 474 words and 24 relocations with a 0xF8 frame and no guards. Keeping the empty base mask explicit lets the compiler merge the two kind paths before storing flags. All 45 neighboring raw C definitions retain their instructions and relocations. The entire generated object is byte-identical.
- scripts/verify-151c9f38-marker.py ran 480 cases each on retail, raw IDO and linked images. Each starts at the argument setup before one of the five JAL sites. The test supplies the sprite submission endpoint and runs the actual memcpy. It checks both successes and failures, descriptor values, copied state and surrounding bytes with two initial stack patterns. Lifetime, style and layer mutations were detected.
- The private 32-bit native harness used retail tables and covered 61,440 cases at each of -O0, -O2 and -O3 with undefined behavior traps. It rejected incorrect kind handling, layer count and backing width. No in-game visual test was run.
- Targeted production Make reproduced all 1,475 objects, the ELF, link map, both binaries and 189,088 protected bytes. Only the target language changed in the progress CSVs. Independent US ROM reconstruction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,901 converted functions match after linking. There are 95,863 guard rows and 4,109 guard-free functions. The inventory has 150 assembly slots (106,288 bytes) and 13 Game frames left for review. No host-port source change.
