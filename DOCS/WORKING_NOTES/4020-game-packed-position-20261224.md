# Packed position update matches directly in C - 2026-12-24

The two signed 16.8 coordinates in `func_1516F864` store their whole parts at +0x0E and +0x12 and their fractions at +0x2A and +0x2B. The two signed 8.8 velocities use the same byte pairs as [the scalers](4017-game-packed-scalers-20261224.md). The updater adds velocity times D_800BE9E4 to each coordinate and keeps the low 24 bits.

Multiplication by 256 avoids shifting negative signed values left. Unsigned arithmetic preserves the wrapping product and sum. Reading the second whole coordinate before finishing the first velocity and using separate position locals reproduced the retail register lifetimes. The explicit low-byte masks allow the temporary results to feed both stores. All 34 words now match after binding the HI16 and LO16 pair. This removes 32 guards.

## Verification

- Run `python3 -B scripts/verify-packed-position.py` with Unicorn installed. The verifier compares raw IDO output after relocation against the linked ELF and retail bytes. It starts at each of the five Game JAL sites, executes its delay slot and checks the entire record at the return address. All 3,200 cases passed, including negative velocities, carries and wraparound.
- Each 32-bit native profile (-O0, -O2 and -O3 with UBSan traps) exercised all 65,536 velocities across nine step values. Both the incorrect shift and incorrect velocity byte failed as expected.
- Separate private trials for `func_1516D678` and `func_1516ECAC` still differed and were excluded.
- The private padded object matched production. Make rebuilt only the affected C unit. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,460 word guards across 1,755 functions and 4,160 guard-free functions (70.33% of 5,915).
