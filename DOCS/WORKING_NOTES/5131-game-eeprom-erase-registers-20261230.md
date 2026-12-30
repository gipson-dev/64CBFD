# EEPROM queue and scratch registers

[eraseEepromSaveSlot](../../conker/src/game_33990.c#L317) advances the
slot pointer with the loop index and skips nonmatching signed IDs.
IDO now places the queue in s5 and scratch buffer in s4. The raw function
matches 57 of 59 words with all 11 relocation bindings and the 56-byte
frame intact. Both writes still run for each matching slot, even if the
first write fails.

At words 40 and 41 the compiler prepares the queue and copies the next
block number into s1. Retail saves the ignored first write result in s1
before preparing the queue. The [verifier](../../scripts/verify-eeprom-erase.py)
checks the two remaining guards and the US slot at 0x3452C.

Run `python3 -B scripts/verify-eeprom-erase.py` with tools revision
`e3a2d55a`. Simulated writes covered 9,216 guest cases, all 59 words,
three rebases, 24 aliases, 120 access boundaries and 192 caller cases.
The native tests passed 594,432 cases at each of -O0, -O2 and -O3.
All eight mutations were detected, including treating a signed slot ID
as unsigned. No physical EEPROM or save files were accessed.

Both compiler profiles preserved the other 17 functions. The padded
object, all 1,475 production object hashes, ELF, map, binary and progress
matched the baseline. The recount found 5,919/5,919 exact and no drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
