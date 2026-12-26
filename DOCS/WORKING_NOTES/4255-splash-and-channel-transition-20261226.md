# Splash and channel transition

## Game

`emitSurfaceSplash` (`func_151D9B8C`) scopes the fallback lifetime and effect kind to the repeating emitter. IDO now produces 201 words and 15 relocations directly, removing 17 guards. The raw body shrank by one word.

That change leaves the compact text ending exactly on a 16-byte boundary. The optional alignment rule in [Note 4096](4096-effect-alignment-20261224.md) requires existing compiler padding, so this owner now uses the standard section padding rule. The last function, `func_151DC484`, still compiles to 134 words with 12 relocations. Its symbol covers 536 bytes. The last four bytes up to 0x151DC6A0 remain zero outside the symbol.

## Init

`setChannelTransition` (`func_1000DF68`) applies a one-frame change immediately. Longer transitions divide the absolute difference by the frame count, use 2 for a zero quotient and cap the step at 32767. Scoping those constants to the ramp restores all 59 words and both relocations directly, including the final no-op. The symbol grows from 232 to 236 bytes and 12 guards retire.

## Checks

- `scripts/verify-surface-splash.py` checked both raw routines and the final zero. It passed 1,664 guest cases across 16 call sites and 144 native cases with four negative controls per profile.
- `scripts/verify-channel-transition.py` passed 2,250 direct and call-site cases across nine callers and 882 native cases with three negative controls per profile.
- Guest tests enter at the target or at a call with prepared arguments and execute the delay slot. External services are controlled. Native profiles were -O0, -O2 and -O3.
- All 110 neighboring compact functions retained their bytes and relative relocation bindings. Both production objects and the linked ELF matched independent predictions changing only the two symbol sizes. The other 1,473 objects, map, binary and progress rows were identical.
- All 5,919 linked C slots match, with zero address drift. The 132 assembly slots are unchanged. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,304 guarded functions use 93,016 rows.
