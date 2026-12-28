# Game record value restore direct - 2026-12-28

[restoreRecordValue](../../conker/src/game/generated_142560.c#L83) (func_151152A8) now emits 48 words and all six relocations directly from the existing IDO -O2 -g3 profile. Removed all 25 register guards from [Note 1762](1762-record-value-restore-match-20261028.md).

Narrowing the masked flag at +0x4F to u8 leaves its two possible values (0 and 4) unchanged. The cast recovers the original integer temporary registers. The signed threshold, wraparound arithmetic, baseline write and floating-point operation order remain unchanged.

## Verification

- [The regression](../../scripts/verify-record-value-restore.py) checks the raw compiler payload and bindings, fitted object, linked slot, original US bytes and 0.05f constant. It verifies the 22-word registry installation window and runs five cases through the five-word indirect call window. These checks cover those windows only.
- 1,584 guest cases cover all flag bytes, signed boundaries and 128 cases with the tick count or factor bound inside the record. All 47 reachable words executed. The redundant subtraction after a return remains present.
- The SDK32 harness passed 393,222 cases per profile at -O0, -O2 and -O3 with UBSan traps and eleven negative controls. The native float conversion cases stay in the defined signed range. No hardware or gameplay check was performed.
- The independently predicted object and ELF were identical to production. All 1,475 object hashes, 20,292 ELF symbols, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift and the inventory retained 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Other trials

For func_15116058, indexing both texture buffers by vertex index times 16 reduced the private difference count from 40 to 32. The temporary registers still differ. The display-list loops in func_15012ED8 and func_1510D8C0 did not yield direct matches. Narrowing the exponent tests in Debugger func_16000F8C left the same five register differences. None of those trials changed production.
