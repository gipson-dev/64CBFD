# Game color table reset - 2026-12-28

[resetMenuColorTable](../../conker/src/game/generated_E4070.c#L73) (func_150B6C90) now needs 13 guards, down from 17 in [Note 1648](1648-color-record-pointer-table-reset-match-20261020.md). IDO emits the status byte setup and the first slot address directly. The 42 raw words become 41 fitted words through 12 replacements and one omission. The frame remains 40 bytes.

The US linker names the second slot D_800D989C. Referencing it directly on IDO moves the redundant address setup from +0x60 to +0x68. The first two slots share the same adjusted high half, so the latter instruction can be omitted in this layout. The native path indexes the original pointer array. Both paths clear all ten slots after publishing the new record, even on factory failure. The view argument is read after the old record is released.

## Verification

- Run `PYTHONPATH=. python3 -B scripts/verify-color-table-reset.py` in WSL with the production build and US image. The verifier checks fresh IDO output, the ledger, the original assembly, the fitted object and the linked US slot. Twelve GNU links across four layouts passed 64 rebase cases. The layout check rejects a pair crossing the adjusted high-half boundary.
- All 944 guest cases passed, including 48 guest-only cases. Coverage included every raw and fitted word, 80 fault prefixes, 128 connected trials covering 144 original helper words, and 64 slot-5 dispatcher cases. Lower heap providers are modeled. This does not establish full gameplay behavior.
- Native 32-bit UBSan tests passed 448 cases per profile at -O0, -O2 and -O3. The -O2 test rejected 12 mutations. The native probe verified 777 distinct aliases and the reset definition. Unrelated non-void return warnings were allowed in the owner probe.
- Both normal and paired compiler profiles preserved the other 19 functions and their relocations against 183cfb904. The menu burst literal check passed. Existing duplicate Make recipes remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
