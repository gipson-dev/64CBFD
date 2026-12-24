# Carried actor release and command 16 - 2026-12-24

[Note 3923](3923-game-carried-actor-events-20261223.md) identified two command targets within a single retail slot. IDO now compiles both directly in game_981E0.c. The table at 0x800863FC points to command 119 at 0x1506D2E8 and command 16 at 0x1506D4EC.

Command 119 selects a carried actor by the low event byte. If it exists, the callback releases it, copies the owner's heading and writes truncated destination coordinates. The second event byte selects a camera-relative pitch and elevated placement or the alternate velocity and gravity settings. Command 16 returns without modifying the actor.

Tools commit `03b98362` validates adjacent C entries in a single recorded slot. The padder rejects changed offsets, a different section, missing bytes, overrides and word patches. IDO emitted 129 words and 20 relocations for command 119, followed immediately by two words for command 16. The final symbol still covers 524 bytes. The second callback receives no separate progress credit. This was the last GLOBAL_ASM in the owner. Its plain C recipe retains the two existing effect units and their relocation order.

## Verification

Run `python3 scripts/verify-carried-release.py` after building. Both pointers and the complete linked slot matched the reference. MIPS ran 2,048 direct and event-walker calls with controlled helpers. SDK32 ran 1,024 pairs per profile at -O0, -O2 and -O3. Eight padder and script preset regression tests passed. All 1,475 production object hashes, the ELF, map, image and 189,088 protected bytes stayed unchanged. Only this slot changed language.

Game reached 5,243 of 5,330 slots (98.37%) and 97.12% of bytes. All 5,916 linked C slots match. The 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

## Remaining Game work

The original 541-slot inventory now has 87 Game assembly slots (59,732 bytes), 47 Init and one Debugger. Run `python3 scripts/verify-assembly-inventory.py --boundaries --registers --interiors` for the live evidence. [Note 3813](3813-game-frame-ownership-audit-20261222.md) describes the PI and decoder boundaries. [Note 3986](3986-assembly-boundaries-20261224.md) and [Note 3988](3988-game-registers-20261224.md) cover shared exits and private calling conventions. The adjacent-entry mechanism requires complete independent functions. It cannot model jumps into shared frames or stack-dependent fallbacks.
