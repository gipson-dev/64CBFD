# Radial callback preserves draw order with one guard - 2026-12-24

In `generated_1D4E00.c`, `func_151A8F6C` draws the angle, draws the radius factor, then reads the scale. The two random helpers advance one seed. Calling both in separate function arguments yielded an exact IDO object but left their evaluation order unspecified. That candidate was rejected.

The explicit float local restores the integer spill at SP+0x24. Both previous corrections at +0x28 and +0x30 are gone. IDO emits 45 of 46 words directly with all three call bindings. The remaining guard at +0x44 changes 0x46002182 to 0x46040182 to preserve retail multiply operand order. This is still guarded C. The callback retains its 48-byte frame and original output write order.

## Verification

- Run `python3 -B scripts/verify-radial-draws.py` from the root after linking. This checks the current source, raw object, guard, linked slot and retail image using the radial callback oracle from Note 1739.
- The 2,816 guest cases cover 256 angles and 16 alias patterns. The suite also exercised 184 fault prefixes and 1,024 callback selection cases, including 768 selections of this routine. It models the random helpers and executes the direction and lookup instructions. Only the selector window of the parent was tested.
- Three native optimization profiles passed. Five deliberate regressions were detected, including reversed random draws. No gameplay claim is made.
- The private padded object matched production. Make recompiled the owner. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,564 word guards across 1,768 functions and 4,147 guard-free functions (70.11% of 5,915).
