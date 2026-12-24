# List removal matches directly in C - 2026-12-24

Moving the result integer before the found-node pointer in `func_1514EDF0` places the pointer at SP+0x34. IDO now emits the correct initialization, address and reload in a 64-byte frame. The loop caches the successor before unlinking each matching node.

## Verification

- Run `python3 -B scripts/verify-list-removal-1514edf0.py` from the repository root. All 32 words match after resolving the two calls. No guard remains.
- The test exercises all 18 direct call windows with every match pattern for lists of zero through five nodes. The 1,134 guest executions use retail search and unlink code and poison each released node before continuing. Both directions of the surviving list are checked. Native 32-bit tests compile the three C routines at -O0, -O2 and -O3.
- Make rebuilt one owner. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,654 word guards across 1,782 functions and 4,133 guard-free functions.
