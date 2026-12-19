# Note 3375 - Bidirectional trace callback

The table at 0x80082EC0 (ROM 0x227980) points to `func_151C71A0`. There is no direct retail JAL to this callback. It returns one immediately for mode 1. Otherwise it rotates a height vector, adds the signed halfword origin, then subtracts that origin to form the displacement. Keeping this rounding step matters for small offsets. Both traces run from the midpoint even when the first misses. Only two hits trigger the 24-argument call to `func_151C756C`.

The alternate source drops arguments and treats the origin as floats. The recovered code follows the retail halfword loads, bit masks and outgoing stack slots. The consumer reads two single-precision scales at frame offsets 0x22C and 0x230. Its new prototype prevents default argument promotion. It remains a zero-return placeholder. IDO now saves a0 through a3 in the incoming argument area before the original three words, growing its symbol from 12 to 28 bytes. The consumer still differs at 574 words out of 587 and receives no credit.

## Verification

IDO produces 239 of 243 words directly. At offsets 0x258 and 0x264 the ledger swaps adjacent independent instructions with no binding changes. The installed 972 bytes at ROM 0x1F4650 match retail. Both unadjusted guest and native 32-bit C (-O0 and -O2) passed 512 cases with modeled helpers. Tools commit `44ea35e9` checks the callback pointer, both directions, the two swaps and all outgoing arguments on double hits. It exercises 256 high flag bytes across five modes and hit combinations. These tests do not establish gameplay behavior.

The prediction, isolated Make and production ELF agreed at `d451b72d24ba55f0db4baa1ce5d5359b909c787f6b85068eb4430eb4ff3c3498`. The comparison accounts for the callback, the typed placeholder, both symbol sizes and a symbol and string table order swap between D_800AAC38 and D_800AE6A8. All 5,924 other named routines, 1,454 other objects and 189,088 protected bytes were unchanged.
