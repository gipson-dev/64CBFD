# Marker cursor matches without guards - 2026-12-24

The [marker cursor](359-game-marker-table-cursor-match-20260928.md) handles mode 8. Naming the idle value of -1 before the helper call lets IDO put a1 first in the comparison with the freshly loaded cursor. The helper can update both cursor and timer. Both are still read after the call.

The only raw instruction change in each compiler profile was the branch at +0x24, from 0x14450015 to 0x14A20015. Symbols and relocations stayed fixed. The separate no-unroll build for func_151E1744 retained all 2,880 bytes of that function. Removing the cursor guard left the padded object identical.

## Verification

Run `python3 -B scripts/verify-marker-cursor.py` with the local US image, ELF, Unicorn and 32-bit toolchain.

- All 76 compiled words matched linked and retail bytes. The 12-entry table at 0x8008FDEC matched retail with the cursor handler in slot 8.
- The MIPS and native tests each exercised 128 cases covering negative states, both timer thresholds, marker scans, the following terminator and event arguments. Each native build at O0, O2 and O3 rejected changes to the idle state and scan threshold. Helpers were modeled and scans assumed a reachable marker. Gameplay and hardware were untested.
- Make compiled generated_20AE20.c in both profiles. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,167 word guards across 1,683 functions and 4,232 guard-free functions (71.55% of 5,915).

## Deferred comparisons

In generated_1E73B0.c, replacing the quad coefficient with D_800AA8A4 changed the instruction schedule. An explicit local for D_800AA7F4 in the impact emitter enlarged its frame from 464 to 472 bytes. The two impact relocation guards remain. The motion decay multiply in func_1514A498 also retained its guard after 100 expression variants failed to reproduce the full slot.
