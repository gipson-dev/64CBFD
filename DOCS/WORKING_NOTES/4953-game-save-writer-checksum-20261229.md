# Game save writer checksum initialization

[writeEepromSaveSlot](../../conker/src/game_33990.c#L213) now initializes the checksum seed before selecting a page. This changes IDO register allocation without moving any buffer reads or writes. Six new direct matches offset two new guards at zero-based word indices 27 and 33. The 292-word writer retains its 96-byte frame and still needs 165 guards.

## Verification

- Run `python3 scripts/verify-eeprom-save-writer.py` from the repository root in the US build environment with Unicorn installed. It checks the raw object, guard rows, linked slot, caller at 0x1501C690 and delay slot. Both raw and retail code passed 192 simulations covering slot selection, generation wrap, field widths, cache state and skipped writes. EEPROM operations were simulated.
- The private native harness compared buffers and slot metadata before and after the change and independently checked the checksum over 768 cases each at O0, O2 and O2 with UBSan.
- Sixteen GNU link rebases passed. Both compiler profiles preserved 17 neighboring routines. The fitted object was unchanged, as were all other 1,474 objects. The independent link and production ELF agreed byte for byte.
- The linked recount found 5,919 matches and zero address drift. The 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
