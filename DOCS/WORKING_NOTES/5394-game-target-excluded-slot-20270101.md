# Actor target exclusion

[selectVisibleActorTarget](../../conker/src/game_83300.c#L2770)
(func_1505DADC) uses a signed 32-bit local for the loop's excluded slot
comparison. The original byte argument still controls the 0xFE range
override. Assigning the slot before initializing distance, stun state
and best slot lets IDO keep the exclusion and result in s7 and s8.

Words 25, 27, 66, 154 and 162 now match directly. IDO emits 170 of 179
words directly. Eight guards exchange s4 and s6 for the actor stride
and stun state. Word 39 exchanges the operands of an addition. The
[verifier](../../scripts/verify-game-target-selection.py) checks the
five recovered words, the sight ray setup and all nine relocations.

## Verification

- The private guest replay used the calls and delay slots at 0x15058D10,
  0x15064270 and 0x1506C8F8. Retail, raw and fitted code each passed
  900 cases checking the selected slot, heading, actor memory, saved
  registers, helper order and ray arguments. Helper responses were
  modeled. No live gameplay or hardware test was run.
- Native 32-bit builds passed 900 cases per profile at -O0, -O2 and -O3
  and detected mutations to pitch, obstruction equality and stun priority.
- Across the 86 functions in the compact object only the five expected
  words changed. Symbol layouts and relocations were unchanged. The
  fitted object, private ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5400-private. A separate
func_1506B3B8 experiment changed a relocation and was rejected.
