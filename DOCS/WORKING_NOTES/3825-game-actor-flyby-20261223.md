# Projectile update and flyby audio - 2026-12-23

The dispatcher func_1513CFE4 reads the callback index at record offset 0x70. Slot 22 of D_80089CB8 at 0x80089D10 holds the only aligned pointer to func_151C2734 in the US image. There are no direct Game calls. A zero return requests removal. The callback still updates movement and expiration after a blocking hit.

The constructor clears the sound handle and listener index and rolls the flyby enable byte. The callback chooses one of eight samples. It tests projected distance against a ten-tick window, excludes zero distance and the end of the remaining travel, and requires a direction cosine above 0.9. The first qualifying view owns subsequent pan updates. An expired handle disables further attempts.

## Matching and verification

- IDO produced 231 words, a 216-byte frame and 28 relocations. Nine scheduling guards move the listener base and X load. Six guards place the two audio outputs four bytes lower. Two bind the cone literal to D_800AAA38. One additional guard in func_151C436C removes the new four-byte compact literal offset from its existing D_800AAA7C reference. The manifest now has 93,667 guards.
- Retail, raw and padded MIPS each passed 1,536 cases through the retail dispatcher including the indirect call and removal decision. Helpers were simulated. Checks included update order, all eight samples, strict distance and cone limits, no views, stale handles, pan flags and a handle change between commands.
- The 32-bit native harness passed 60 cases each at -O0 and -O2. Both builds rejected inclusive cone, lead and travel limits and a changed playback volume.
- Production Make rebuilt the owner. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,774 converted functions matched with no address drift.
- All 541 original slots verified. The 277 remaining assembly entries span 230,568 bytes with 139 Game frames for review. The full US ROM matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
