# Surface splash and repeating emitter - 2026-12-23

Recovered func_151D9B8C in game_2062D0.c. The Game text contains 16 direct calls from ten C and six assembly callers. No aligned pointer literals were found. The existing eleven-argument declaration matches the observed stack slots. The selector uses D_8008FD04, distinct from the spray table D_8008FCD0.

The 40-byte descriptor selects the surface effect and converts the indefinite lifetime -1 to 300 with the timed flag clear. The random byte precedes the low and high variant bits. Host code makes this draw order explicit. After a successful splash, the repeat flag and triangle basis gate a second effect. The normalized normal must have a dot product below -0.5 with the downward axis. Callback 74 (func_151D9EB0 at D_8008A4E8[74]) consumes a 24-byte payload at offset 0x28, including a timer, scale, position, alpha, variant and selector.

## Compiler comparison

The unpadded IDO body has 202 words, a 216-byte frame and 15 relocation bindings. It uses a branch-likely delay slot to reload the return address on a failed angle test and jumps past the common reload. Retail uses an ordinary branch to the common reload. The successful path has the same instruction multiset after excluding the branch and duplicate load. Retail schedules the lifetime and sentinel loads earlier. Seventeen expected-word guards adjust three earlier exits, normalize that schedule and omit the redundant reload at raw offset 0x25C. All relocation bindings remain intact. The full padded object matches the frozen owner, including the 201-word retail slot. This remains a candidate for compiler-only recovery.

## Checks

Each of the retail, raw and padded MIPS versions passed 1,664 cases using the 16 actual JAL sites and delay slots, 13 selector entries and eight input combinations. The tests checked defined descriptor and payload fields, draw order, allocation failures, repeat gating, triangle failure, angle equality and stack restoration. External geometry, random, allocation and copy routines were mocked. Native 32-bit tests passed 144 cases at each of -O0 and -O2 with undefined-behavior traps. Both builds rejected mutations to lifetime, angle comparison, payload destination and scale. No gameplay test was run.

Production Make compiled the owner. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,733 existing word guards. All 5,788 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 263 assembly functions occupy 217,904 bytes, including 125 frames for further caller and ABI review.
