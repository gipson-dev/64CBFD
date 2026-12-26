# Callback attachment update

Game `updateCallbackAttachment` (`func_151D7264`) emits all 81 words and seven relocations directly from C. This removes the nine guards from [Note 1145](1145-game-record-callback-update-conversion-20261008.md).

The routine takes the typed record address before calling the selected function. It snapshots the previous position and validity bit, then reads the live flag and position after dispatch. The distance helper may change the threshold and attached pointer. Keeping their reads after that call restores the original behavior. Separate clear paths preserve the three distinct calls to `func_151D77C8` in the retail image.

## Verification

- `scripts/verify-callback-attachment.py` compares the compiler output and relocations with the padded object. Both relocated streams equal the 324 bytes at ROM 0x204714. The aligned scan found the function pointer at ROM 0x22F0B0 and no direct JAL.
- Each stream passed 3,360 modeled cases covering all 81 words, 120 connected cases using table slots 2 through 4, and 16 allocation cases. The fault checks exercised 624 missing bytes and 32 reduced-memory cases. The slot-zero integration test from `scripts/verify-joint-position.py` passed 160 cases through the linked caller.
- Native tests ran 67,736 cases each at -O0, -O2 and -O3. Three controls at -O2 detected changes to the failure flag, prior validity check and strict distance comparison. The synthetic callback table covers every unsigned selector. This does not establish the valid retail selector range or gameplay behavior.
- All 1,475 production object hashes, the ELF, map, binary and progress rows were unchanged. All 5,919 linked C functions match and the inventory retains 132 assembly slots. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Direct matches total 4,584 of 5,919 (77.45%). Game has 3,982 of 5,246 (75.91%). The 1,335 remaining guarded functions use 93,481 rows.
