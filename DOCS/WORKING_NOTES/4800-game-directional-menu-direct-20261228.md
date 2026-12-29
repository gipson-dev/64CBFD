# Directional menu records match directly from C

[submitDirectionalMenuRecords](../../conker/src/game/generated_E4070.c#L310) (func_150B7220) now emits all 116 retail words and eight relocation sites directly under the existing IDO profile. All 106 previous guards are retired. The four submissions retain the behavior described in [Note 2852](2852-game-directional-menu-records-match-20261203.md).

The width comparison selects the horizontal extent with a conditional expression. Computing the packed coordinates inline and retaining the low half of the center Y as a u16 lets IDO keep X, extent and Y in s0, s1 and s2. The packed X and Y spills land at SP+0x34 and SP+0x30 in the 128-byte frame. Unsigned arithmetic preserves wraparound before signed conversion to float.

## Reproduction

After a US build in WSL, run `python3 -B scripts/verify-directional-menu.py`. The [regression check](../../scripts/verify-directional-menu.py) rejects any matching guard for the function, compiles the primary owner using the Make command, compares raw and fitted words and bindings, and checks the linked address and bytes against the prepared US image.

## Evidence

The original and revised compact objects agreed on all 19 other primary functions and their relocations. Independent fitting reproduced the complete 21-function object and the ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions matched with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The existing directional menu models ran against the current source and linked symbols in a private harness. All 6,144 guest cases passed across four rounding modes and changing provider environments, visiting every target word. The 32-bit native builds passed 6,144 cases each at -O0, -O2, -O3 and separate-unit LTO. Eight source mutations and a wrong-arity LTO control were detected. Native comparisons cover 51 defined bytes of each 60-byte descriptor.

The retail caller func_1502460C ran 1,024 cases across four streams (retail, compiler, private fitted and production). Command type 5 and opcode 0x43 exercised the four argument words and table reload. The caller harness models the producer and creator services. It does not exercise the allocator or runtime visuals.
