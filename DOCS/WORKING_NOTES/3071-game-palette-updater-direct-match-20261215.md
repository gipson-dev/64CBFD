# 3071. Palette updater matches directly from C

2026-12-15 · Game · `func_1510CB10` · 170 words

[The palette updater](../../conker/src/game/generated_139FC0.c) now compiles
to the entire original 680-byte slot at `0x1510CB10`, ROM `0x139FC0` through
`0x13A268` exclusive. IDO 5.3 emits all 170 words with its existing
`-O2 -g3 -mips2 -o32` profile and 0x68-byte frame. No target guards,
insertions, omissions, padding words or compiler overrides are needed.

## What changed

[Note 973](973-game-palette-updater-and-connected-color-qualification-20261004.md)
recovered the behavior. That implementation used 168 words plus two padding
words and differed at 135 positions. The explicit magnitude choice restored
the full length. A typed player stride of 0x9A0 locates the flag at 0x5F0.
Capturing the selector before the doubled tick step, narrowing the shifted
phase at the call, keeping the sample in a float and reusing the signed
difference recovered the original register lifetimes. The last two word
differences were the store and reload of the selector at SP+0x54.

A nonzero first target byte selects the custom row for all three channels.
The update keeps the full stepped value when forming the adjustment. It
wraps the stored color to a byte before clamping both color channels to
127. The phase update retains both halfword stores. After the loop only
the selector is cleared.

[The viewport renderer](../../conker/src/game/generated_138520.c) passes
its signed halfword slot to the updater at `0x1510BAD0`. Its declaration
now agrees with the updater's full-width parameter. Its complete object
remained byte-identical. The updater calls `func_150489B0` at `0x1510CCAC`.

## Verification

- Raw C and independently assembled retail code agree on all 23 relocations
  and every instruction. Both padding paths agree. All 13 neighbors and
  the normalized data pools are unchanged. GNU ld linked the raw, padded
  and reference objects at five placements including HI16 carry boundaries.
- All 28 palette and viewport tests passed in the private build and again
  after installation. The [palette tests](../../tools/tests/test_game_palette_updater.py)
  now require the complete compiler output and linked slot to equal ROM.
  They exercised 398,353 native cases, 1,251 paired routine traces and
  three invalid-index prefixes. The oracle covers finite products. These
  checks do not establish hardware exception behavior or gameplay parity.
- The private Make build, independent substitution link, whole-image
  prediction and ordinary production Make build agree. The only changes
  are 423 bytes of updater code and one symbol-size byte. All 5,947 other
  named functions, 1,454 other objects, 189,088 protected data bytes across
  720 owners, conversion rows and the existing guard ledger are unchanged.
  Seven negative controls were rejected. Production ELF SHA-256 is
  `5f4727f54701c174fc1be2822099857b666daaf030e7c2ded1b83ac213c60fc3`.
- The installed recount is **5,033 / 5,527 (91.06%)** overall and
  **4,360 / 4,854 (89.82%)** in Game. There are 494 differences and no
  address drift. Another 218 matches reach 95% at this denominator.
- The sampled host scene output still has stubs. Active host build provenance
  is unconfirmed. No host builds, saves or Release artifacts changed.

## Open work

The previous lead, `func_150A6360`, remains uncredited. Four of its 90 slot
words already serve as [shared assembly returns](766-game-entity-scan-producer-assembly-restoration-20261003.md).
A private finite-input draft passed 4,108 cases per optimization level, but
a normal cast failed 48. Each of six tested IDO intrinsic spellings added
a call where the original uses `cvt.w.s` with the current rounding mode.
Keep that rounding behavior and the scanner's entry at `0x150A64C0` intact.

Next compare the 163-word texture setup `func_1510CE60` against the
[existing C recovery](965-game-texture-resource-setup-resolver-and-attachment-recovery-20261004.md)
and its caller `func_1502FE10`.
