# 3275 - Billboard submission

## Behavior

`func_15149550` builds a request from the effect packet. Optional lookup uses the truncated X and Z coordinates. Modes 1 and 2 select kinds 19 and 113. The default path draws kind 19 or 20. Another draw supplies the low bit of the creation flags. On successful allocation the function copies 80 bytes of interpolation targets to actor offset 0x110 and returns the actor. Allocation failure skips the copy.

This resolves the submission stub from [Note 3274](3274-game-radial-spray-match-20261218.md). The seven retail callers are `func_15013DE8`, `func_150C29F0`, `func_150C2C00`, `func_1514AB5C`, `func_1514AD9C`, `func_1514B034` and `func_151A5660`. Their complete linked slots match retail. Sharing the 72-byte input layout with the radial burst preserves that caller's machine code. The old-style parameter declarations retain IDO's argument promotions for the spray caller.

## Inherited phase

`func_1514AB5C` leaves packet offset 0x3C unwritten. Retail forwards that word into target offset 0x4C, which becomes actor offset 0x15C. The native path copies the representation without a floating-point operation. The tests supply eight bit patterns including negative zero, a subnormal, infinity and NaNs. These tests verify propagation. They do not establish a unique value for an unwritten stack slot or prove gameplay behavior.

## Verification

The 240-byte frame and all 186 words at ROM [0x176A00, 0x176CE8) match directly. No word patches were added. Twelve relocation sites matched in five layouts. The shared 112-byte literal pool and all 35 neighbors retained their output.

Retail, raw, padded and linked replay covered all 186 instructions across 128 cases. Native 32-bit GCC matched every initialized request and target field at -O0, -O2 and -O3, with six deliberate changes detected. Private and production Make matched the independent image prediction with ten reordered symbol entries. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. SHA-256 `5a1f55a91b59cfeb86cfc169dcfb3451892b5f92ea15defdb054bd350bc5520b`.
