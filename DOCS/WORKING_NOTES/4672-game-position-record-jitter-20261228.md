# Game position record jitter - 2026-12-28

[updatePositionRecordJitter](../../conker/src/game/generated_1A89B0.c#L39) (func_1517B500) emits all 122 words and seven relocations directly under IDO -O2 -g3. This removes the 54 guards from [Note 2841](2841-game-position-record-jitter-match-20261202.md).

Repeating the table threshold in the comparison and subtraction lets IDO reuse one byte load and shift. No store or call intervenes. The range local now holds only the distance from 41. The four-argument callback signature, wrapped counter multiply, random calls and both coordinate copies are unchanged.

## Verification

- [The regression](../../scripts/verify-position-record-jitter.py) compares raw IDO output, fitted object, ELF and US bytes and checks the callback pointer at ROM offset 0x231988.
- Each MIPS stream passed 3,072 cases across all signed byte values, all table indices, threshold boundaries and wrapped counter extremes, with separate and aliased coordinate outputs. The RNG stub changes the input after the first copy to check reloads and call counts.
- SDK32 passed 1,536 cases per profile at -O0, -O2 and -O3 with UBSan traps. Controls caught an exclusive threshold, a wrong shift and a wrong remainder divisor. Tests call the callback directly with synthetic RNG values. No hardware or gameplay test was performed.
- The independently predicted object and ELF were identical to production. All 1,475 object hashes, 20,292 ELF symbols, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift and the inventory retained 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
