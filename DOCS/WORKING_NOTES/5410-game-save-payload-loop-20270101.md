# EEPROM payload copy loop

[writeEepromSaveSlot](../../conker/src/game_33990.c#L216) (func_15006BEC)
copies the same 27 payload bytes in ascending order. The for loop starts
at zero, so the first test always succeeds. The explicit comparison to
zero keeps IDO's temporary allocation from [Note 5122](5122-game-save-byte-scheduling-20261230.md).

Only words 103 and 104 changed in the raw object. The low relocation for
D_800D2E4C now precedes the index clear. Both match retail directly.
The 96-byte frame and 56 relocations remain intact. IDO emits 170 of 292
words directly, leaving 122 guards. No new guards were added.

## Verification

- [The writer check](../../scripts/verify-eeprom-save-writer.py) checks the
  two restored words and the address binding, the complete ledger for this
  function, retail slot and caller. Raw and linked code each passed 192
  simulations across all three slots, including rollover and skipped writes.
- A private non-PIE native harness compared previous and current source on
  768 cases each at -O0, -O2 and -O2 with UBSan. It checked the full 128-byte
  buffer and slot state. All EEPROM operations were simulated. No real save
  or hardware was used.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5420-private.
