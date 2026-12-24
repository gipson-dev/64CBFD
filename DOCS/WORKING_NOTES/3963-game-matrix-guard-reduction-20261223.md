# Matrix guard reduction - 2026-12-23

## Fixed identity and floating translation

The previous func_150A7B80 build expanded eight 64-bit clears into pairs of word stores. The oversized body went into .game_overflow and 14 patches replaced its trampoline and padding. Targeted IDO -O2 -mips3 -o32 emits all eight doubleword stores, four diagonal halfword stores, constant load and return in the 14 executable words. The final two words are alignment. Five guards change v0 to t0 for the diagonal constant. The destination must be eight-byte aligned as in the original code. IDO warns about MIPS III with 32-bit ucode. Removing -o32 produced identical instructions and the same warning. The 64-bit stores are intentional for this VR4300 leaf.

For func_150A7DA0 the first argument remains a matrix pointer. The three o32 argument words are copied unchanged into the translation row, including signed zeros and NaN payloads. The volatile union keeps the float and word stores interleaved without the old empty conditional or unused label. At -O2 the final store occupies the return delay slot. Five guards select f4 instead of f0 across one load and four stores, down from six guards. The 19 executable words have one alignment word.

## Verification

- scripts/verify-matrix-leaves.py compiled both sources without the padder. It checked the exact register masks and compared the raw and retail MIPS store sequences, intermediate memory, final matrices and bounds across 256 inputs per routine. The production linked slots match retail byte for byte.
- Private 32-bit C tests checked 1,024 inputs at each of -O0, -O2 and -O3 and rejected two deliberately wrong stores.
- Targeted Make rebuilt only the two owners. The other 1,473 objects, progress files and 189,088 protected bytes are unchanged. The raw binary is identical after removing only the old 132-byte overflow body at file offset 0x25A630. The two remaining Game overflow bodies total 184 bytes. Linked ELF SHA-256 is 2643e196debe395187b057bbe4b69c2ab8005fc060b746684a702a4d6c310173.
- All 5,896 converted functions remain byte-exact. Guards fell from 95,775 to 95,765 with 4,107 guard-free functions. There is no new conversion credit. Independent ROM reconstruction matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

This changes the N64 build only. No host renderer or gameplay changes were tested.
