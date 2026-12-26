# Actor effect dispatch

## Game

The IDO build of `func_151C9BA0` (`dispatchActorEffectCommand`) now reads the actor ID through the existing one-based linker symbol. The byte at 0x800CBFA8 + slot ? 0x32C is the ID at offset four of D_800CC2D0[slot - 1]. Slot zero bypasses the lookup. Native builds keep the typed array access. The object uses the standard read-only data binding for jtbl_800AADBC. This removes four reference guards. The instruction order was already correct.

## Verification

- All 146 words and 24 relocation sites agree after naming the table. All 44 compact neighbors retained their instructions and relative relocations.
- `scripts/verify-player-switches.py` compared all 51 destinations to retail and checked the trailing lens literals. The earlier switches and 3,360 status cases passed.
- `scripts/verify-actor-effect-dispatch.py` exercised 1,704 guest cases against the original, raw and padded streams. It covered every dispatcher and reset instruction. The current SDK signatures passed 960 cases per native profile at -O0, -O2 and -O3. The reset body runs with controlled callbacks. This checks dispatch behavior only.
- Production Make retained all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C slots match without drift. Assembly inventory remains 132. The independently rebuilt US ROM matches all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,291 guarded functions use 92,729 rows.
