# 3613. Menu camera paths and page changes, 2026-12-21

`func_151E6C1C` replaces the zero-return placeholder in `conker/src/game/generated_20AE20.c`. The only direct caller, `func_1512A360`, passes the unsigned player byte at offset 0x23D at 0x1512A36C and ignores the return value. The handler uses a 0x9A0 camera stride. It reads the active menu through `D_8008FDD4`.

## Behavior

The two pages use six and eight choices. The handler eases rotation and zoom separately, follows the first non-backtracking link at each waypoint, and samples two adjacent spline segments for focus and eye. Two- and three-point paths use linear interpolation. It applies the page transition offset, updates the selected item, submits sounds and toggles actors. Field names describe observed use. The route traversal assumes valid acyclic game data with room for both extra samples in the 16-element arrays.

## Verification

- IDO emits 1,129 words, a 0x1A8 frame and 34 calls. Of these words, 1,018 match at their original positions. The other 111 rows swap two temporary registers during camera indexing, reschedule one path length reload and move the 0xF8 actor key into the call delay slot. The latter shifts an entire region together. The normalizer checks both compact bytes and relocations and preserves every instruction.
- The paired Make build preserves all 59 other functions in the object. The final 4,516 bytes match retail at ROM [0x2140CC, 0x215270). The independent image prediction, isolated Make and production ELF agree on SHA-256 `887a0e5722a2372ca94edfa83c04a86ec2b45f090330302cdc9b5cf44bfa5624`.
- Tools commit `3e9d36f9` compares the unadjusted compact code to retail across 512 synthetic MIPS cases and 173 retail block starts. Both use the ROM sine and spline functions. The native -O0 and -O2 runs reproduce 3,015,752 bytes each, checking sine inputs and replaying the guest sine outputs. Waypoint positions, actor lookups and sound callbacks are simulated. Live menu rendering and gameplay remain untested.
- The production audit covers 1,455 objects, 5,914 other sized functions and 189,088 protected bytes. The recount gives 5,498 / 5,510 (99.78%) overall and 4,825 / 4,837 (99.75%) in Game. All 12 differences are in Game with zero address drift.
