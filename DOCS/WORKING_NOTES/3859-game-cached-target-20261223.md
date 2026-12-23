# Cached target fallback in func_150538CC

[Note 3858](3858-game-actor-dispatch-20261223.md) identified the actor argument at both indirect calls. The owner now declares a void callback taking a struct127 pointer. Neither caller consumes a return value. Keep the 1,027-word body in assembly while the cached path depends on incoming stack contents.

## Why the fallback differs

With a route record, actor byte +0x221 selects the target. The -1 path calls func_150883B0 with output pointers sp+0xC4 and sp+0xBC. A cached index skips that call. If the target is missing or rejected, the callback writes 0.5 and bit 6 of D_8008FDBC to the slots. A valid cached target skips those stores too.

For kind 14, age byte +0x81 below 10, or squared horizontal distance above 1,000,000, the fallback reads both slots at 0x15053BB4 and 0x15053BD8. With an initial record value of 0.5, inputs 0.25 and 0.75 produce 0.46875 and 0.53125. Independently, 0x112 and 0x2A5 produce 0x12 and 0xA5 at record +0x2F. For kind 13 at age 10, distance 1,000 still takes the direct path and 1,001 falls back.

## Reproduction and limits

Run `python3 scripts/verify-150538cc-routes.py` with Unicorn from the repository root. Both US images passed 144 route probes each through func_15022998 and the dispatch window at 0x1504AB00. The record lookup and target search execute normally. The probe replaces the route geometry update at 0x15087350 with a return in emulated RAM and stops before subsequent movement. Another 44 checks per image enter the two switches independently and verify destinations, including out-of-range defaults. The tables at 0x80099378 and 0x800993C0 cover 2 through 18 and 3 through 17 respectively.

Before conversion, trace live target creation, retention and invalidation through the real route update and both callers. Establish whether these inputs occur in gameplay and what supplies the slots. Initializing them to fixed defaults would change the observed behavior. Reading uninitialized C locals would be undefined.

The scoped production build preserved all 1,475 object hashes, map, ELF, progress files, 189,088 protected bytes and decompressed image. All 541 original slots verified. Of 247 remaining assembly routines, 109 frames remain for caller review. All 5,804 converted functions still match, with no guard changes. The 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
