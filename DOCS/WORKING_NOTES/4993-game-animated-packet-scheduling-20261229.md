# Game animated packet scheduling

[drawAnimatedTexturePacket](../../conker/src/game_1944C0.c#L454)
(`func_15167C58`) submits the texture, render flags and projected packet.
Retail loads the mode with a signed byte load. Even 0xFF becomes -1 and
selects pair 3. The alternate pair 9 path remains in the original code.

Making the comparison explicit and reversing the order of the two OR
operands recovers the retail table load order. The 75-word body now matches
36 words directly. Only register fields differ in the other 39 words.
The 112-byte frame and all five relocation sites match.

## Verification

Run `python3 scripts/verify-animated-packet.py` with the US build.

- Compared retail and raw IDO across 492 guest cases including every mode
  byte, signed frame offsets and setup mutations. Only the three unreachable
  pair 9 instructions were unvisited.
- The descriptor 3 callback window in func_151674F8 passed 240 cases.
  Helpers are modeled. The full caller and live rendering were not tested.
- SDK32 O0, O2 and O3 each ran 40 cases and detected all ten mutations.
- The private padded object and independent ELF matched the baseline.
  Production preserved 1,475 object hashes, ELF, map, binary and progress.
- All 5,919 converted functions match without drift. The 845 guarded
  functions use 71,739 modifying and 2,851 check-only rows. The
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
