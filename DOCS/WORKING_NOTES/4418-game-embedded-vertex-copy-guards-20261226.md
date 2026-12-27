# Embedded vertex copy guard reduction

copyObjectPositionToVertex (func_1514143C) in game_16DC80.c now emits the full 15-word slot. The destination pointer lives at object offset 0x154, or 0x44 within the block at 0x110. Advancing the byte pointer inside the null check recovers the block address and three separate pointer loads. This replaces the 13 guards and two insertions in [Note 106](106-game-embedded-vertex-copy-match-20260926.md) with five substitutions and no insertions.

At offsets 0x04 through 0x14 IDO schedules the block advance before the null branch and loads X before the first destination reload. Retail advances after the branch delay slot and reads the pointer first. The null path reads only the pointer in both versions. The schedules agree for the tested valid memory layouts. Fault order for invalid addresses is not assumed equivalent.

## Verification

Run python3 -B scripts/verify-game-embedded-vertex-copy.py under WSL. The test compares the five guard inputs and outputs, production, ELF and retail at ROM offset 0x16E8EC. The function address appears at ROM offset 0x22E82C. The decompressed image has no direct JAL to this address.

- 144 guest cases per image reached every word in raw and fitted code. They checked exact access order, null destinations, separate and overlapping storage, pointer redirection after X or Y, float bit patterns and saved registers.
- Native SDK32 UBSan checked 65,536 null and non-null pairs per profile at -O0, -O2 and -O3 using struct210. No dispatcher, hardware or gameplay testing was performed.

The private padded object including 15 neighbors and the independently linked ELF matched the baseline byte for byte. The existing sqrtf intrinsic warning remains. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,237 remaining guards cover 1,079 Game, 57 Init and one Debugger function.
