# Game billboard depth stores

[attachActorBillboardPair](../../conker/src/game/generated_100810.c#L71) (func_150D3360) initializes the first billboard's fourth depth slot before the visibility and subtype fields. It then clears slots 0 through 2. These are independent zero stores with no intervening read or call. See [the original caller and layout audit](3913-game-linked-billboards-20261223.md).

The compiler now emits the retail halfword stores at +0x3BC, +0x3C0 and +0x3C4. Six earlier guards at +0x3A4 through +0x3B8 check the reordered stores and retain their original replacements. IDO matches 362 of 450 words directly, with a 520-byte frame and 35 unchanged relocation bindings. All 88 remaining guards change words.

## Guard accounting

Run `python scripts/verify-guard-counts.py` after rebuilding US progress. The script joins C owners by filename and function, counts each guarded owner once and checks the README. Append `--write` to update the table. An insertion or omission counts once even if the row also replaces a word. Relocation-only edits count as modifications. An isolated stale-count test failed as expected and the writer restored the exact original README bytes.

## Verification

The private Note 3913 harness was rerun with the current callback prototype. Retail, compact and fitted MIPS agreed in 384 cases including 192 through the caller. Both native profiles (-O0 and -O2) matched the 255,420-byte trace and detected the two deliberate mutations. The full buffer comparison covered 131,368 bytes. Native name validation passed.

The independently fitted object and linked ELF matched their baselines. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. All 5,919 converted functions matched with zero drift. The inventory retained 132 assembly entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
