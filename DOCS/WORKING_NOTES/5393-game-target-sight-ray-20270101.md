# Actor target sight ray

[selectVisibleActorTarget](../../conker/src/game_83300.c#L2770)
(func_1505DADC) reads all three destination coordinates through the
current slot of the 26-element actor array. The cached pointer still
serves the eligibility checks. The ray starts 80 units above the actor
and retains the original unraised Y difference.

Removing the separate target Z temporary and using index-first addition
restores all 14 reordered instructions in words 117 through 136. IDO now
emits 165 of 179 words directly. The remaining guards cover 13 saved
register changes and one exchanged operand pair at word 39. The
[verifier](../../scripts/verify-game-target-selection.py) requires the
entire ray setup in retail order and all nine relocation sites unchanged.

## Verification

- The private guest replay used the calls and delay slots at 0x15058D10,
  0x15064270 and 0x1506C8F8. Retail, raw and fitted code each passed
  900 cases checking the selected slot, heading, actor memory, saved
  registers, helper order and ray arguments. Helper responses were
  modeled. No live gameplay or hardware test was run.
- Native 32-bit builds passed 900 cases per profile at -O0, -O2 and -O3
  and detected mutations to pitch, obstruction equality and stun priority.
- Across the 86 functions in the compact object only the 14 expected
  words changed. Symbol layouts and relocations were unchanged. The
  fitted object, private ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence and exploratory indexing screens are in
conker/build/asm-5399-private. Only the verified ray change is adopted.
