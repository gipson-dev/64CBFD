# Tracked slot handler matches directly in C - 2026-12-24

Command zero clears the word at owner offset 0x44 when it matches the first event word. Command 0x2D exchanges matching words in either direction. Sharing the clear exit keeps the store ahead of the return. This removes the four guards from [Note 327](327-game-mode-driven-slot-updater-match-20260927.md).

## Verification

Run `python3 -B scripts/verify-tracked-slot.py` against the current sources.

- Both IDO profiles emit all 28 words without relocations. Compared with the frozen source, each compact object consumes four bytes of tail padding. Later symbols and relocations move together by four bytes, with the rest of the text unchanged. The complete padded object matches production.
- func_1516944C reads the callback at D_8008B4A8 + type * 0x34 + 0x1C. Types 0x2F and 0x4E account for both pointers at ROM offsets 0x230910 and 0x230F5C. There are no direct jumps or calls to the handler.
- The retail dispatcher and func_1516968C ran 4,096 MIPS cases covering both types, both list banks, every command byte and four match combinations. Each case called the handler once with the expected arguments. The generic release check used a mismatched identity. Three 32-bit UBSan builds passed 3,072 native cases. No gameplay session was run.
- Make compiled generated_1D92F0.c twice, including the companion profile for func_151AECA0. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,304 word guards across 1,715 functions and 4,200 guard-free functions (71.01% of 5,915).
